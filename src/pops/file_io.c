#include "headers/file_io.h"
#include "headers/file_search.h"
#include "headers/index.h"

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
 * Visão geral: Abre o arquivo e puxa o cabeçalho, quando cabível. Se for alterar o arquivo, também atualiza o status
 * Entradas: (popsFile*) do arquivo, (char[]) do modo de abertura do arquivo
 * Saída: --
 * Escreve em disco: Se for alterá-lo, escreve 1 byte (status)
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do cabeçalho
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
 * Visão geral: Lê cabeçalho do disco para a RAM
 * Entradas: (popsFile*) do arquivo
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do cabeçalho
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
 * Visão geral: Escreve cabeçalho para o disco
 * Entradas: (popsFile*) do arquivo
 * Saída: --
 * Escreve em disco: 1 cabeçalho
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do cabeçalho
 */
void store_pops_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.status,         sizeof(char),          1, file->file);
	fwrite(&file->head.topoLista,      sizeof(long long int), 1, file->file);
	fwrite(&file->head.proxByteOffset, sizeof(long long int), 1, file->file);
	fwrite(&file->head.nroRegRem,      sizeof(int),           1, file->file);
	fwrite(&file->head.nroPoPs,        sizeof(int),           1, file->file);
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
	fflush(file->file); // Garante que o fwrite grave o buffer naquele instante
}

/*
 * Coordena as inserções de registros
 * Entrada: arquivo PoPs aberto em rb+, e quantidade de inserções.
 * Grava os novos registros, atualiza a AVL e salva o índice ao final
 * Os arquivos permanecem abertos para serem finalizados depois da chamada
 */
void pops_insertions (popsFile* file, int insertions) {

    AVL tree = load_index_tree(&file->index);

    if (tree == NULL) { // Verificação clássica
        printf("Falha no processamento do arquivo.\n");
        exit(0);
    }

    file->index.head.status = '0'; // Gravando instabilidade momentânea do arquivo
    store_index_header(&file->index);

    for (int i = 0; i < insertions; i++) {
        popsReg current;
        read_pops_reg(&current);

        long long int offset = insert_pops_reg(file, &current);
        insert_pops_index(tree, current.idPoPs, offset);
    }

    store_pops_index(file, tree);
    freeAVL(tree);
}

/*
 * Função: pops_reg_to_disk
 * Visão geral: Grava um novo registro no disco -> acha a posição e chama pops_reg_to_disk(). Além disso, atualiza o índice de acordo.
 * Entradas: (popsFile*) do arquivo de destino e (popsReg*) do registro novo
 * Saída: offeset da posição do registro inserido
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do registro inserido
 */
// 
long long int insert_pops_reg (popsFile* file, popsReg* neu) { // neu = new (alemão), mas sem keyword reservada
	long long int offset = file->head.topoLista;
	int size = 0;
	long long int encadeamento;

	// Lê o topo da lista (WorstFit)
	if (offset != -1) {
		fseek(file->file, offset +sizeof(char), SEEK_SET);
		fread(&size, sizeof(int), 1, file->file);
		fread(&encadeamento, sizeof(long long int), 1, file->file);
// DEBUG: printf("Lista: %lld (%d), encadeamento = %lld\n", offset, size, encadeamento);
// DEBUG: printf("Min: %d\n", neu->tamanhoRegistro);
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

	return offset;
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

	// Pula lixo, e posiciona o cursor no fim do registro, quando necessário (inserção em espaços maiores)
	fseek(file->file, neu->tamanhoRegistro - total, SEEK_CUR);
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
void remove_pops_reg(popsFile* file, long long int offset) {
// DEBUG: printf("Start: %d\n", (int)ftell(file->file));
	// removido
	char status_rem = '1';
	fwrite(&status_rem, sizeof(char), 1, file->file);

	// tamanhoRegistro
	int reg_size;
	fread(&reg_size, sizeof(int), 1, file->file);
// DEBUG: printf("Size: %d\n", reg_size);
// DEBUG: printf("Now: %d\n", (int)ftell(file->file));
// DEBUG: printf("This: %lld (%d)\n", offset, reg_size);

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
// DEBUG: printf("Lista: %lld (%d)\n", encadeamento, lista_size);
			if (lista_size <= reg_size) // Acrescenta antes
				break;
			prev_encadeamento = encadeamento;
			fread(&encadeamento, sizeof(long long int), 1, file->file);
		} while (encadeamento != -1 && lista_size > reg_size);

// DEBUG: printf("prev_lista: %lld\nprox_lista: %lld\n", prev_encadeamento, encadeamento);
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

// DEBUG: printf("Before: %d\n", (int)ftell(file->file));
		// Volta para onde estava
		fseek(file->file, offset +sizeof(char) +sizeof(int), SEEK_SET);
	}
// DEBUG: printf("Now: %d\n", (int)ftell(file->file));
	
	// Encadeia o próximo na lista
	// encadeamentoLista
	fwrite(&encadeamento, sizeof(long long int), 1, file->file);

	// Demais campos
	// Definido a tempo de compilação, no DEFINE, inicializado uma vez
	static char buf[GARBAGE_LEN];
	if (!buf[0])
		memset(buf, '$', GARBAGE_LEN);
	fwrite(buf, sizeof(char), reg_size -sizeof(char) -sizeof(int) -sizeof(long long int), file->file);
// DEBUG: printf("End: %d\n", (int)ftell(file->file));

	// Atualiza header (RAM)
	file->head.nroRegRem++;
	file->head.nroPoPs--;
}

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

void print_pops_reg (popsReg* reg) {
	// idPoPs
	if (reg->idPoPs == -1)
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
	if (reg->siglaPais[0] == '$')
		printf("NULO\n");
	else
		printf("%c%c\n", reg->siglaPais[0], reg->siglaPais[1]);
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
