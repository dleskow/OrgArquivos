#include "headers/file_io.h"
#include "headers/file_search.h"

/*
 * Função: create_pops_file
 * Visão geral: Cria arquivo pops .bin a partir de entrada .csv no formato especificado e ordem das colunas fixa
 * Entradas: (FILE*) do arquivo .csv e (popsFile*) do arquivo a ser criado
 * Saída: (void)
 * Escreve em disco: 2x o header, N registros
 * Posição do cursor no arquivo após uso: fim do header
 */
void create_pops_file (FILE* in, popsFile* file) {
	// Inicia arquivo
	file->head = (popsHeader){'0', -1, POPS_HEADER_SIZE, 0, 0};
	store_pops_header(file);

	// Lê registros e os guarda no arquivo
	char line[120];
	char* line_ptr;
	char* pos;
	popsReg read = {'0', 0, -1, -1, -1, '$'}; // Standard values
	fgets(line, sizeof(line), in); // Pula o header do .csv
	while (fgets(line, sizeof(line), in)) {
		read.tamanhoRegistro = 21;
		line_ptr = line;
		// Skip line counter
		pos = strsep(&line_ptr, ",");
		// idPoPs
		pos = strsep(&line_ptr, ",");
		if (pos[0])
			read.idPoPs = atoi(pos);
		else read.idPoPs = -1;
		// nomePoPs
		pos = strsep(&line_ptr, ",");
		sprintf(read.nomePoPs, "%.150s", pos);
		read.tamanhoRegistro += strlen(read.nomePoPs);
		// nomePais
		pos = strsep(&line_ptr, ",");
		sprintf(read.nomePais, "%.150s", pos);
		read.tamanhoRegistro += strlen(read.nomePais);
		// siglaPais
		pos = strsep(&line_ptr, "\n");
		if (pos[0])
			read.siglaPais[0] = pos[0];
		else read.siglaPais[0] = '$';
		if (pos[1])
			read.siglaPais[1] = pos[1];
		else read.siglaPais[1] = '$';

		pops_reg_to_disk(file, &read); // Pois não precisa alterar posição do cursor
		file->head.nroPoPs++;
		file->head.proxByteOffset += read.tamanhoRegistro;
	}

	// Acaba de mexer no arquivo
	file->head.status = '1';
	store_pops_header(file);
}


// Abre o arquivo e puxa o cabeçalho, quando cabível
void open_pops_file (popsFile* file, char mode[]) {
	// Abre arquivo pops
	file->file = fopen(file->name, mode);
	if (!file->file) {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
	// Trunca o arquivo, então não precisa ler o header
	if (strstr(mode, "w"))
		return;

	read_pops_header(file);
	if (file->head.status != '1') {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
}

// Lê o cabeçalho
void read_pops_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fread(&file->head.status,         sizeof(char),          1, file->file);
	fread(&file->head.topoLista,      sizeof(long long int), 1, file->file);
	fread(&file->head.proxByteOffset, sizeof(long long int), 1, file->file);
	fread(&file->head.nroRegRem,      sizeof(int),           1, file->file);
	fread(&file->head.nroPoPs,        sizeof(int),           1, file->file);
}

// Grava o cabeçalho
void store_pops_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.status,         sizeof(char),          1, file->file);
	fwrite(&file->head.topoLista,      sizeof(long long int), 1, file->file);
	fwrite(&file->head.proxByteOffset, sizeof(long long int), 1, file->file);
	fwrite(&file->head.nroRegRem,      sizeof(int),           1, file->file);
	fwrite(&file->head.nroPoPs,        sizeof(int),           1, file->file);
}


// Abre o arquivo de index e acessa o cabeçalho, quando possivel
void open_index_file (indexFile* file, char mode[]) {
	// Abre arquivo de index
	file->file = fopen(file->name, mode);
	if (!file->file) {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
	// Se você vai só escrever ele (acessando pela primeira vez), então não precisa ler o header
	if (strstr(mode, "w"))
		return;

	// Se vai ler, é preciso consultar o status
	read_index_header(file);
	if (file->head.status != '1') {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
}
// Lê o cabeçalho do arquivo de índice
void read_index_header (indexFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fread(&file->head.status,         sizeof(char),          1, file->file);
}

// Grava o cabeçalho do arquivo de índice
void store_index_header (indexFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.status,         sizeof(char),          1, file->file);
}

/*
// Grava um novo registro
void store_pops_reg (popsFile* file, popsReg* neu) { // neu = new (alemão), mas sem keyword reservada
	int rrn = file->head.topoPilha;
	// file->head.nroPares++;
	if (rrn == -1)
		rrn = file->head.proxRRN++;
	fseek(file->file, CONECTA_HEADER_SIZE + CONECTA_REG_SIZE * rrn, SEEK_SET);
	if (file->head.topoPilha != -1) {
		fseek(file->file, sizeof(char), SEEK_CUR); // Skip status field
		fread(&file->head.topoPilha, sizeof(int), 1, file->file);
		file->head.nroRegRem--;
		fseek(file->file, -1 * (sizeof(char)+sizeof(int)), SEEK_CUR);
	}
	pops_reg_to_disk(file, neu);
}
*/

/*
 * Função: pops_reg_to_disk
 * Visão geral: Escreve registro para o disco
 * Entradas: (popsFile*) do arquivo de destino e (popsReg*) do registro de origem
 * Saída: (void)
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo após uso: fim do registro em questão
 */
void pops_reg_to_disk (popsFile* file, popsReg* neu) { // neu = new (alemão), mas sem keyword reservada
	const char separator = STR_SEPARATOR; // Pois precisa de um endereço

	// Campos de tamanho fixo
	fwrite(&neu->removido,          sizeof(char),                     1, file->file);
	fwrite(&neu->tamanhoRegistro,   sizeof(int),                      1, file->file);
	fwrite(&neu->encadeamentoLista, sizeof(long long int),            1, file->file);
	fwrite(&neu->idPoPs,            sizeof(int),                      1, file->file);
	fwrite(&neu->siglaPais,         sizeof(char),                     2, file->file);

	// Campos de tamanho variável
	fwrite(&neu->nomePoPs,          sizeof(char), strlen(neu->nomePoPs), file->file);
	fwrite(&separator,              sizeof(char),                     1, file->file);
	fwrite(&neu->nomePais,          sizeof(char), strlen(neu->nomePais), file->file);
	fwrite(&separator,              sizeof(char),                     1, file->file);
}

/*
// Atualiza um registro
void update_pops_reg (popsFile* file, popsReg* reg, int rrn) {
	fseek(file->file, CONECTA_HEADER_SIZE + CONECTA_REG_SIZE * rrn + sizeof(char) + sizeof(int), SEEK_SET);
	// id
	if (reg->idPoPs     == NO_FILTER_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->idPoPs,          sizeof(int) , 1, file->file);
	// idPoPsConectado
	if (reg->idPoPsConectado == NO_FILTER_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->idPoPsConectado, sizeof(int) , 1, file->file);
	// velocidade
	if (reg->velocidade    == NO_FILTER_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->velocidade,      sizeof(int) , 1, file->file);
	// unidadeMedida
	if (reg->unidadeMedida   == NO_FILTER_CHAR)
		fseek(file->file, sizeof(char), SEEK_CUR);
	else
		fwrite(&reg->unidadeMedida,   sizeof(char), 1, file->file);
}

// Remove registro
void remove_pops_reg(popsFile* file, int rrn) {
	fseek(file->file, CONECTA_HEADER_SIZE + CONECTA_REG_SIZE * rrn, SEEK_SET);
	char status_rem = '1';
	int encad = file->head.topoPilha;
	fwrite(&status_rem, sizeof(char), 1, file->file);
	fwrite(&encad, sizeof(int), 1, file->file);
	// Definido a tempo de compilação
	const int garbage_len = sizeof(char) + 3*sizeof(int);
	char buf[garbage_len];
	memset(buf, '$', garbage_len);
	fwrite(buf, garbage_len, 1, file->file);
	file->head.topoPilha = rrn;
	file->head.nroRegRem++;
	// file->head.nroPares--;
}

void read_pops_reg (popsReg* reg) {
	*reg = (popsReg){'0', -1, -1, -1, -1, '$'};
	char value[40];
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->idPoPs = atoi(value);
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->idPoPsConectado = atoi(value);
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->velocidade = atoi(value);
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->unidadeMedida = value[1]; // Just skip the 1st "
}
*/

void print_pops_reg (popsReg* reg) {
	// id
	if (reg->idPoPs == -1)
		printf("NULO ");
	else
		printf("%d ", reg->idPoPs);
	// siglaPais
	if (reg->siglaPais[0] == '$')
		printf("NULO ");
	else
		printf("%c%c ", reg->siglaPais[0], reg->siglaPais[2]);
	// nomePoPs
	if (reg->nomePoPs[0] == '\0')
		printf("NULO ");
	else
		printf("%s ", reg->nomePoPs);
	// nomePais
	if (reg->nomePais[0] == '\0')
		printf("NULO\n");
	else
		printf("%s\n", reg->nomePais);
}

void print_pops_header (popsFile* file) {
	printf(
		"status:          \"%c\"\n"
		"topoLista:       %lld\n"
		"proxByteOffset: %lld\n"
		"nroRegRem:       %d\n"
		"nroPares:        %d\n\n",
		file->head.status,
		file->head.topoLista,
		file->head.proxByteOffset,
		file->head.nroRegRem,
		file->head.nroPoPs
	);
}
