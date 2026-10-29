#include "headers/file_io.h"

// Inserção no arquivo
void create_pops_file (FILE* in, popsFile* file) {
	file->head = (popsHeader){'0', -1, 0, 0, 0};
	store_pops_header(file);
	char line[120];
	char* line_ptr;
	char* pos;
	popsReg read = {'0', -1, -1, -1, -1, '$'}; // Standard values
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
		// printf("%d %d %d %c\n", read.idPoPs, read.idPoPsConectado, read.velocidade, read.unidadeMedida);
		store_pops_reg(file, &read);
		file->head.nroPares++;
	}
	file->head.status = '1';
	store_pops_header(file);
}

// Abre o arquivo e puxa o cabeçalho, quando cabível
void open_pops_file (popsFile* file, char mode[]) {
	file->file = fopen(file->name, mode);
	if (!file->file) {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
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
	fread(&file->head.status,    sizeof(char), 1, file->file);
	fread(&file->head.topoPilha, sizeof(int) , 1, file->file);
	fread(&file->head.proxRRN,   sizeof(int) , 1, file->file);
	fread(&file->head.nroRegRem, sizeof(int) , 1, file->file);
	fread(&file->head.nroPares,  sizeof(int) , 1, file->file);
}

// Grava o cabeçalho
void store_pops_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.status,    sizeof(char), 1, file->file);
	fwrite(&file->head.topoPilha, sizeof(int) , 1, file->file);
	fwrite(&file->head.proxRRN,   sizeof(int) , 1, file->file);
	fwrite(&file->head.nroRegRem, sizeof(int) , 1, file->file);
	fwrite(&file->head.nroPares,  sizeof(int) , 1, file->file);
}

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
	fwrite(&neu->removido,          sizeof(char), 1, file->file);
	fwrite(&neu->encadeamentoPilha, sizeof(int) , 1, file->file);
	fwrite(&neu->idPoPs,            sizeof(int) , 1, file->file);
	fwrite(&neu->idPoPsConectado,   sizeof(int) , 1, file->file);
	fwrite(&neu->velocidade,        sizeof(int) , 1, file->file);
	fwrite(&neu->unidadeMedida,     sizeof(char), 1, file->file);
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

void print_pops_reg (popsReg* reg) {
	// id
	if (reg->idPoPs == -1)
		printf("NULO ");
	else
		printf("%d ", reg->idPoPs);
	// idPoPsConectado
	if (reg->idPoPsConectado == -1)
		printf("NULO ");
	else
		printf("%d ", reg->idPoPsConectado);
	// velocidade
	if (reg->velocidade == -1)
		printf("NULO ");
	else
		printf("%d ", reg->velocidade);
	// unidadeMedida
	if (reg->unidadeMedida == '$')
		printf("NULO\n");
	else
		printf("\"%c\"\n", reg->unidadeMedida);
}

void print_pops_header (popsFile* file) {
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
