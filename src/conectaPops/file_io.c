#include "headers/file_io.h"

/*
 * Função: create_conn_file
 * Visão geral: Cria arquivo conectaPops .bin a partir de entrada .csv no formato especificado e ordem das colunas fixa
 * Entradas: (FILE*) do arquivo .csv e (conectaPopsFile*) do arquivo a ser criado
 * Saída: --
 * Escreve em disco: 2x o header, N registros
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do header
 */
void create_conn_file (FILE* in, conectaPopsFile* file) {
	file->head = (conectaPopsHeader){'0', -1, 0, 0, 0};
	store_conn_header(file);
	char line[120];
	char* line_ptr;
	char* pos;
	conectaPopsReg read = {'0', -1, -1, -1, -1, '$'}; // Valores iniciais
	// +1 para pular o header do .csv
	fgets(line, sizeof(line), in);
	while (fgets(line, sizeof(line), in)) {
		line_ptr = line;
		// id
		pos = strsep(&line_ptr, ",");
		if (pos[0])
			read.idPoPs = atoi(pos);
		// idPoPsConectado
		pos = strsep(&line_ptr, ",");
		if (pos[0])
			read.idPoPsConectado = atoi(pos);
		// velocidade
		pos = strsep(&line_ptr, ",");
		if (pos[0])
			read.velocidade = atoi(pos);
		// unidadeMedida
		pos = strsep(&line_ptr, "\n");
		if (pos[0])
			read.unidadeMedida = pos[0];

		// Salva em disco e atualiza header
		conn_reg_to_disk(file, &read); // Pois não precisa alterar posição do cursor
		file->head.nroPares++;
		file->head.proxRRN++;
	}

	// Acaba de mexer e fecha arquivo
	file->head.status = '1';
	store_conn_header(file);
}

/*
 * Função: open_conn_file
 * Visão geral: Abre o arquivo e puxa o header, quando cabível. Se for alterar o arquivo, também atualiza o status
 * Entradas: (conectaPopsFile*) do arquivo, (char[]) do modo de abertura do arquivo
 * Saída: --
 * Escreve em disco: Se for alterá-lo, escreve 1 byte (status)
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do header
 */
void open_conn_file (conectaPopsFile* file, char mode[]) {
	file->file = fopen(file->name, mode);
	if (!file->file) {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
	if (strstr(mode, "w"))
		return;

	read_conn_header(file);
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
		fseek(file->file, CONECTA_HEADER_SIZE -sizeof(char), SEEK_CUR);
	}
}

/*
 * Função: read_conn_header
 * Visão geral: Lê header do disco para a RAM
 * Entradas: (conectaPopsFile*) do arquivo
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do header
 */
void read_conn_header (conectaPopsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fread(&file->head.status,    sizeof(char), 1, file->file);
	fread(&file->head.topoPilha, sizeof(int) , 1, file->file);
	fread(&file->head.proxRRN,   sizeof(int) , 1, file->file);
	fread(&file->head.nroRegRem, sizeof(int) , 1, file->file);
	fread(&file->head.nroPares,  sizeof(int) , 1, file->file);
}

/*
 * Função: store_conn_header
 * Visão geral: Escreve header no disco
 * Entradas: (popsFile*) do arquivo
 * Saída: --
 * Escreve em disco: 1 header
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do header
 */
void store_conn_header (conectaPopsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.status,    sizeof(char), 1, file->file);
	fwrite(&file->head.topoPilha, sizeof(int) , 1, file->file);
	fwrite(&file->head.proxRRN,   sizeof(int) , 1, file->file);
	fwrite(&file->head.nroRegRem, sizeof(int) , 1, file->file);
	fwrite(&file->head.nroPares,  sizeof(int) , 1, file->file);
}

/*
 * Função: conn_reg_to_disk
 * Visão geral: Escreve registro para o disco
 * Entradas: (conectaPopsFile*) do arquivo de destino e (conectaPopsReg*) do registro de origem
 * Saída: --
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo requerida antes do uso: início do registro de destino
 * Posição do cursor no arquivo após uso: fim do registro em questão
 */
void conn_reg_to_disk (conectaPopsFile* file, conectaPopsReg* neu) { // neu = new (alemão), mas sem keyword reservada
	fwrite(&neu->removido,          sizeof(char), 1, file->file);
	fwrite(&neu->encadeamentoPilha, sizeof(int) , 1, file->file);
	fwrite(&neu->idPoPs,            sizeof(int) , 1, file->file);
	fwrite(&neu->idPoPsConectado,   sizeof(int) , 1, file->file);
	fwrite(&neu->velocidade,        sizeof(int) , 1, file->file);
	fwrite(&neu->unidadeMedida,     sizeof(char), 1, file->file);
}

/*
 * Função: conn_reg_from_disk
 * Visão geral: Lê registro do disco para a RAM
 * Entradas: (conectaPopsFile*) do arquivo, (conectaPopsReg*) do registro de destino
 * Saída: (bool) -> false se registro removido
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: início do registro de origem
 * Posição do cursor no arquivo após uso: fim do registro lido
 */
bool conn_reg_from_disk (conectaPopsFile* file, conectaPopsReg* read) {
	// Verifica se removido
	fread(&read->removido, sizeof(char), 1, file->file);
	if (read->removido == '1') {
		fseek(file->file, CONECTA_REG_SIZE -sizeof(char), SEEK_CUR);
		return false;
	}

	// Pula encadeamentoPilha
	fseek(file->file, sizeof(int), SEEK_CUR);

	// Lê o resto do registro
	fread(&read->idPoPs,          sizeof(int) , 1, file->file);
	fread(&read->idPoPsConectado, sizeof(int) , 1, file->file);
	fread(&read->velocidade,      sizeof(int) , 1, file->file);
	fread(&read->unidadeMedida,   sizeof(char), 1, file->file);
	return true;
}

/*
 * Função: update_conn_reg
 * Visão geral: Atualiza registro no disco de acordo com as atualizações
 * Entradas: (conectaPopsFile*) do arquivo, (conectaPopsReg*) do registro de atualização
 * Saída: --
 * Escreve em disco: até 1 registro (depende do quanto o atualizar)
 * Posição do cursor no arquivo requerida antes do uso: início do registro de destino
 * Posição do cursor no arquivo após uso: fim do registro em questão
 */
void update_conn_reg (conectaPopsFile* file, conectaPopsReg* reg) {
	// Pula campos de controle
	fseek(file->file, sizeof(char) + sizeof(int), SEEK_CUR);
	// id
	if (reg->idPoPs     == NO_FILTER_CONN_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->idPoPs,          sizeof(int) , 1, file->file);
	// idPoPsConectado
	if (reg->idPoPsConectado == NO_FILTER_CONN_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->idPoPsConectado, sizeof(int) , 1, file->file);
	// velocidade
	if (reg->velocidade    == NO_FILTER_CONN_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->velocidade,      sizeof(int) , 1, file->file);
	// unidadeMedida
	if (reg->unidadeMedida   == NO_FILTER_CONN_CHAR)
		fseek(file->file, sizeof(char), SEEK_CUR);
	else
		fwrite(&reg->unidadeMedida,   sizeof(char), 1, file->file);
}

/*
 * Função: insert_conn_reg
 * Visão geral: Grava um novo registro no disco -> pega a posição na pilha e chama conn_reg_to_disk()
 * Entradas: (conectaPopsFile*) do arquivo de destino e (conectaPopsReg*) do registro novo
 * Saída: --
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do registro inserido
 */
void insert_conn_reg (conectaPopsFile* file, conectaPopsReg* neu) { // neu = new (alemão), mas sem keyword reservada
	// Pega posição a inserir na pilha
	int rrn = file->head.topoPilha;

	// Se pilha vazia, inserir no fim do arquivo
	if (rrn == -1)
		rrn = file->head.proxRRN++;
	// Vai para a posição correta
	fseek(file->file, CONECTA_HEADER_SIZE + CONECTA_REG_SIZE * rrn, SEEK_SET);

	// Atualiza a pilha, caso necessário
	if (file->head.topoPilha != -1) {
		fseek(file->file, sizeof(char), SEEK_CUR); // Skip status field
		fread(&file->head.topoPilha, sizeof(int), 1, file->file);
		file->head.nroRegRem--;
		fseek(file->file, -1 * (sizeof(char)+sizeof(int)), SEEK_CUR);
	}

	// Escreve em disco
	conn_reg_to_disk(file, neu);
	// TODO: usar nroPares?
	file->head.nroPares++;
}

/*
 * Função: remove_conn_reg
 * Visão geral: Remove um registro e acrescenta seu espaço à pilha de removidos
 * Entradas: (conectaPopsFile*) do arquivo, (int) do rrn do registro, para acrescentar à pilha
 * Saída: --
 * Escreve em disco: 1 registro
 * Posição do cursor no arquivo requerida antes do uso: Início do registro sendo removido
 * Posição do cursor no arquivo após uso: fim do registro em questão
 */
void remove_conn_reg(conectaPopsFile* file, int rrn) {
	// Remoção do registro no disco
	char status_rem = '1';
	int encadeamento = file->head.topoPilha;
	fwrite(&status_rem, sizeof(char), 1, file->file);
	fwrite(&encadeamento, sizeof(int), 1, file->file);
	// Sobrescreve o restante do registro com "lixo"
	const int garbage_len = sizeof(char) + 3*sizeof(int); // Definido a tempo de compilação
	char buf[garbage_len];
	memset(buf, '$', garbage_len);
	fwrite(buf, garbage_len, 1, file->file);

	// Atualiza header
	file->head.topoPilha = rrn;
	file->head.nroRegRem++;
	// TODO: usar nroPares?
	file->head.nroPares--;
}

/*
 * Função: read_conn_reg
 * Visão geral: Lê registro de stdin (lida com NULO)
 * Entradas: (conectaPopsReg*) do registro novo
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void read_conn_reg (conectaPopsReg* reg) {
	*reg = (conectaPopsReg){'0', -1, -1, -1, -1, '$'};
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

/*
 * Função: print_conn_reg
 * Visão geral: Printa registro em stdout (lida com NULO)
 * Entradas: (conectaPopsReg*) do registro a ser printado e (conectaPrintMode) do modo de print
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void print_conn_reg (conectaPopsReg* reg, conectaPrintMode mode) {
	// Muda o fim da linha no caso do Merge
	char end = mode == CONN_MERGE ? ' ' : '\n';

	// id
	if (mode == CONN_NORMAL) {
		if (reg->idPoPs == -1) // Nunca ocorre
			printf("NULO ");
		else
			printf("%d ", reg->idPoPs);
	}

	// idPoPsConectado
	if (reg->idPoPsConectado == -1) // Nunca ocorre
		printf("NULO ");
	else
		printf("%d ", reg->idPoPsConectado);

	// velocidade
	if (reg->velocidade == -1)
		printf("NULO ");
	else
		printf("%d ", reg->velocidade);

	// unidadeMedida
	if (mode == CONN_MERGE) {
		if (reg->unidadeMedida == '$')
			printf("NULO%c", end);
		else
			printf("%c%c", reg->unidadeMedida, end);
	} else {
		if (reg->unidadeMedida == '$')
			printf("NULO%c", end);
		else
			printf("\"%c\"%c", reg->unidadeMedida, end);
	}
}

/*
 * Função: print_conn_header
 * Visão geral: (Apenas para debug) Printa header do (conectaPopsFile)
 * Entradas: (conectaPopsFile*) do arquivo em questão
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void print_conn_header (conectaPopsFile* file) {
	printf( "statua:    \"%c\"\n"
		"topoPilha: %d\n"
		"proxRRN:   %d\n"
		"nroRegRem: %d\n"
		"nroPares:  %d\n\n",
		file->head.status,
		file->head.topoPilha,
		file->head.proxRRN,
		file->head.nroRegRem,
		file->head.nroPares
	);
}
