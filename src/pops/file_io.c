#include "headers/file_io.h"

/*
 * Função: create_pops_file
 * Visão geral: Cria arquivo pops .bin a partir de entrada .csv no formato especificado e ordem das colunas fixa
 * Entradas: (FILE*) do arquivo .csv e (popsFile*) do arquivo a ser criado
 * Saída: --
 * Escreve em disco: 2x o header, N registros
 * Posição do cursor no arquivo requerida antes do uso: --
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
	popsReg read = {'0', 0, -1, -1, '$', '\0', '\0'}; // Standard values
	fgets(line, sizeof(line), in); // Pula o header do .csv

	while (fgets(line, sizeof(line), in)) {
		read.tamanhoRegistro = MIN_POPS_REG_SIZE;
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

/*
 * Função: open_pops_file
 * Visão geral: Abre o arquivo e puxa o header, quando cabível. Se for alterar o arquivo, também atualiza o status
 * Entradas: (popsFile*) do arquivo, (char[]) do modo de abertura do arquivo
 * Saída: --
 * Escreve em disco: Se for alterá-lo, escreve 1 byte (status)
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do header
 */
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

	// Se for alterar o arquivo, já altera o header para status = '0'
	if (strstr(mode, "+")) {
		file->head.status = '0';
		// Mexe no disco
		fseek(file->file, 0, SEEK_SET);
		fwrite(&file->head.status, sizeof(char), 1, file->file);
		fseek(file->file, POPS_HEADER_SIZE -sizeof(char), SEEK_CUR);
	}
}

/*
 * Função: read_pops_header
 * Visão geral: Lê header do disco para a RAM
 * Entradas: (popsFile*) do arquivo
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do header
 */
void read_pops_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fread(&file->head.status,         sizeof(char),          1, file->file);
	fread(&file->head.topoLista,      sizeof(long long int), 1, file->file);
	fread(&file->head.proxByteOffset, sizeof(long long int), 1, file->file);
	fread(&file->head.nroRegRem,      sizeof(int),           1, file->file);
	fread(&file->head.nroPoPs,        sizeof(int),           1, file->file);
}

/*
 * Função: store_pops_header
 * Visão geral: Escreve header no disco
 * Entradas: (popsFile*) do arquivo
 * Saída: --
 * Escreve em disco: 1 header
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do header
 */
void store_pops_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.status,         sizeof(char),          1, file->file);
	fwrite(&file->head.topoLista,      sizeof(long long int), 1, file->file);
	fwrite(&file->head.proxByteOffset, sizeof(long long int), 1, file->file);
	fwrite(&file->head.nroRegRem,      sizeof(int),           1, file->file);
	fwrite(&file->head.nroPoPs,        sizeof(int),           1, file->file);
}

/*
 * Função: insert_pops_reg
 * Visão geral: Grava um novo registro no disco -> acha a posição e chama pops_reg_to_disk(). Além disso, atualiza o índice de acordo
 * Entradas: (popsFile*) do arquivo de destino e (popsReg*) do registro novo
 * Saída: --
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do registro inserido
 */
void insert_pops_reg (popsFile* file, popsReg* neu) { // neu = new (alemão), mas sem keyword reservada
	long long int offset = file->head.topoLista;
	int size = 0;
	long long int encadeamento;

	// Lê o topo da lista (WorstFit)
	if (offset != -1) {
		fseek(file->file, offset +sizeof(char), SEEK_SET);
		fread(&size, sizeof(int), 1, file->file);
		fread(&encadeamento, sizeof(long long int), 1, file->file);
	}

	// Se couber no topo da lista, insere e arruma encadeamento
	if (size >= neu->tamanhoRegistro) {
		neu->tamanhoRegistro = size;
		file->head.topoLista = encadeamento;
		file->head.nroRegRem--;
		fseek(file->file, -sizeof(char) -sizeof(int) -sizeof(long long int), SEEK_CUR);
	// Else insere no fim do arquivo (se lista vazia ou topo da lista muito pequeno)
	} else {
		offset = file->head.proxByteOffset;
		file->head.proxByteOffset += neu->tamanhoRegistro;
		fseek(file->file, offset, SEEK_SET);
	}

	file->head.nroPoPs++;
	// Insere de fato (cursor do arquivo já foi ajustado à posição correta)
	pops_reg_to_disk(file, neu);

	// Adiciona ao índice
	insert_pops_index(file->index.index, neu, offset);
}

/*
 * Função: pops_reg_to_disk
 * Visão geral: Escreve registro para o disco
 * Entradas: (popsFile*) do arquivo de destino e (popsReg*) do registro de origem
 * Saída: --
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo requerida antes do uso: início do registro de destino
 * Posição do cursor no arquivo após uso: fim do registro em questão
 */
void pops_reg_to_disk (popsFile* file, popsReg* neu) { // neu = new (alemão), mas sem keyword reservada
	const char separator = STR_SEPARATOR; // Pois precisa de um endereço
	int total = MIN_POPS_REG_SIZE;
	int len;

	// Campos de tamanho fixo
	fwrite(&neu->removido,          sizeof(char),          1, file->file);
	fwrite(&neu->tamanhoRegistro,   sizeof(int),           1, file->file);
	fwrite(&neu->encadeamentoLista, sizeof(long long int), 1, file->file);
	fwrite(&neu->idPoPs,            sizeof(int),           1, file->file);
	fwrite(&neu->siglaPais,         sizeof(char),          2, file->file);

	// Campos de tamanho variável
	len = strlen(neu->nomePoPs);
	total += len;
	fwrite(&neu->nomePoPs,          sizeof(char),        len, file->file);
	fwrite(&separator,              sizeof(char),          1, file->file);

	len = strlen(neu->nomePais);
	total += len;
	fwrite(&neu->nomePais,          sizeof(char),        len, file->file);
	fwrite(&separator,              sizeof(char),          1, file->file);

	// Sobrescreve o resto do registro com lixo, quando necessário (inserção/update em espaços maiores)
	static char buf[GARBAGE_LEN];
	if (!buf[0])
		memset(buf, '$', GARBAGE_LEN);
	fwrite(&buf, sizeof(char), neu->tamanhoRegistro -total, file->file);
}

/*
 * Função: pops_reg_from_disk
 * Visão geral: Lê registro do disco para a RAM
 * Entradas: (popsFile*) do arquivo, (popsReg*) do registro de destino
 * Saída: (bool) -> false se registro removido
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: início do registro de origem
 * Posição do cursor no arquivo após uso: fim do registro lido
 */
bool pops_reg_from_disk (popsFile* file, popsReg* read, readMode mode) {
	// Se removido, pula o registro e retorna falso
	fread(&read->removido,        sizeof(char), 1, file->file);
	fread(&read->tamanhoRegistro, sizeof(int),  1, file->file);
	if (read->removido == '1') {
		fseek(file->file, read->tamanhoRegistro-sizeof(char)-sizeof(int), SEEK_CUR);
		return false;
	}

	// Senão, lê o registro inteiro
	// Pula encadeamentoPilha
	fseek(file->file, sizeof(long long int), SEEK_CUR); 

	// Lê campos 
	// Campos de tamanho fixo
	fread(&read->idPoPs,    sizeof(int) , 1, file->file);
	if (mode == INDEX) { // Se for apenas para indexar, não precisa ler o resto
		fseek(file->file, read->tamanhoRegistro -2*sizeof(int) -sizeof(char) -sizeof(long long int), SEEK_CUR);
		return true;
	}
	fread(&read->siglaPais, sizeof(char), 2, file->file);

	// Campos de tamanho variável
	char buffer[2 * MAX_CAMPOS_VARIAVEIS];
	char* buffer_ptr = buffer;
	char* string;
	fread(&buffer, read->tamanhoRegistro -2*sizeof(int) -3*sizeof(char) -sizeof(long long int), 1, file->file);

	// Lida com os separadores das strings
	string = strsep(&buffer_ptr, "|");
	strcpy(read->nomePoPs, string); // Sem perigo de BOF, porque restringimos as strings MAX_CAMPOS_VARIAVEIS já na entrada
		string = strsep(&buffer_ptr, "|");
	strcpy(read->nomePais, string);
	return true;
}

/*
 * Função: update_pops_reg
 * Visão geral: Atualiza um registro (RAM)
 * Entradas: (popsReg*) do registro a ser atualizado e (popsReg*) com as atualizações ao registro
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void update_pops_reg (popsReg* reg, popsReg* update) {
	// idPoPs
	if (update->idPoPs != NO_FILTER_POPS_INT)
		reg->idPoPs = update->idPoPs;

	// siglaPais
	if (update->siglaPais[0] != NO_FILTER_POPS_CHAR)
		strcpy(reg->siglaPais, update->siglaPais);

	// nomePoPs
	if (update->nomePoPs[0] != NO_FILTER_POPS_CHAR)
		strcpy(reg->nomePoPs, update->nomePoPs);

	// nomePais
	if (update->nomePais[0] != NO_FILTER_POPS_CHAR)
		strcpy(reg->nomePais, update->nomePais);

	// tamanhoRegistro --> retorna em update
	update->tamanhoRegistro = MIN_POPS_REG_SIZE + strlen(reg->nomePoPs) + strlen(reg->nomePais);
}

/*
 * Função: remove_pops_reg
 * Visão geral: Remove um registro e acrescenta seu espaço à lista de removidos
 * Entradas: (popsFile*) do arquivo, (long long int) do byte_offset
 * Saída: --
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo requerida antes do uso: Início do registro sendo removido
 * Posição do cursor no arquivo após uso: fim do registro em questão
 */
void remove_pops_reg (popsFile* file, long long int offset) {
	// removido
	char status_rem = '1';
	fwrite(&status_rem, sizeof(char), 1, file->file);

	// tamanhoRegistro
	int reg_size;
	fread(&reg_size, sizeof(int), 1, file->file);

	// Busca posição na lista de remoção
	// Para tal, passeia pelo arquivo, descobre posição, aí usa offset para voltar aonde estava e acrescentar à lista, sem precisar de ftell
	int pos = file->head.topoLista;
	int long long encadeamento = file->head.topoLista;
	if (encadeamento == -1) {
		file->head.topoLista = offset;
	} else {
		// Acha a posição na lista
		int lista_size;
		int prev_encadeamento = 0;
		do {
			fseek(file->file, encadeamento +sizeof(char), SEEK_SET);
			fread(&lista_size, sizeof(int), 1, file->file);
			if (lista_size <= reg_size) // Acrescenta antes
				break;
			prev_encadeamento = encadeamento;
			fread(&encadeamento, sizeof(long long int), 1, file->file);
		} while (encadeamento != -1 && lista_size > reg_size);

		// Ajusta prox do anterior na lista
		if (!prev_encadeamento) // Então prev é no header
			file->head.topoLista = offset;
		else if (encadeamento == -1) { // Já está no fim da lista, aka no registro certo, então mais perto
			fseek(file->file, -sizeof(long long int), SEEK_CUR);
			fwrite(&offset, sizeof(long long int), 1, file->file);
		} else { // Meio da lista mesmo
			fseek(file->file, prev_encadeamento +sizeof(char) +sizeof(int), SEEK_SET);
			fwrite(&offset, sizeof(long long int), 1, file->file);
		}

		// Volta para onde estava
		fseek(file->file, offset +sizeof(char) +sizeof(int), SEEK_SET);
	}
	
	// Encadeia o próximo na lista
	// encadeamentoLista
	fwrite(&encadeamento, sizeof(long long int), 1, file->file);

	// Demais campos
	// Definido a tempo de compilação, no DEFINE, inicializado uma vez
	static char buf[GARBAGE_LEN];
	if (!buf[0])
		memset(buf, '$', GARBAGE_LEN);
	fwrite(buf, sizeof(char), reg_size -sizeof(char) -sizeof(int) -sizeof(long long int), file->file);

	// Atualiza header (RAM)
	file->head.nroRegRem++;
	file->head.nroPoPs--;
}

/*
 * Função: read_pops_reg
 * Visão geral: Lê registro de stdin (lida com NULO)
 * Entradas: (popsReg*) do registro novo
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void read_pops_reg (popsReg* reg) {
	*reg = (popsReg){'0', 0, -1, -1, '$', '\0', '\0'};
	char value[10];

	// idPoPs
	scanf("%s", value);
	if (!strstr(value, "NULO")) // Nunca deve ocorrer NULO em idPoPs
		reg->idPoPs = atoi(value);

	// Strings
	ScanQuoteString(reg->nomePoPs);
	ScanQuoteString(reg->nomePais);
	ScanQuoteString(reg->siglaPais);
	if (reg->siglaPais[0] == '\0')
		strcpy(reg->siglaPais, "$$");

	// Calcula tamanhoRegistro
	reg->tamanhoRegistro = MIN_POPS_REG_SIZE + strlen(reg->nomePoPs) + strlen(reg->nomePais);
}

/*
 * Função: print_pops_reg
 * Visão geral: Printa registro em stdout (lida com NULO)
 * Entradas: (popsReg*) do registro a ser printado e (popsPrintMode) do modo de print
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void print_pops_reg (popsReg* reg, popsPrintMode mode) {
	// idPoPs
	if (reg->idPoPs == -1) // Nunca ocorre
		printf("NULO ");
	else
		printf("%d ", reg->idPoPs);

	// nomePoPs
	if (reg->nomePoPs[0] == '\0')
		printf("NULO ");
	else
		printf("%s ", reg->nomePoPs);

	// nomePais
	if (reg->nomePais[0] == '\0')
		printf("NULO ");
	else
		printf("%s ", reg->nomePais);

	// siglaPais
	if (mode == POPS_MERGE) {
		if (reg->siglaPais[0] == '$')
			printf("NULO");
		else
			printf("%c%c", reg->siglaPais[0], reg->siglaPais[1]);
	} else {
		if (reg->siglaPais[0] == '$')
			printf("NULO\n");
		else
			printf("%c%c\n", reg->siglaPais[0], reg->siglaPais[1]);
	}
}

/*
 * Função: print_pops_header
 * Visão geral: (Apenas para debug) Printa header do (popsFile)
 * Entradas: (popsFile*) do arquivo em questão
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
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
