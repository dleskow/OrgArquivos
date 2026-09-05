#include "headers/file_io.h"

// Inserção no arquivo
void create_file (FILE* in, popsFile* file) {
	file->head = (Header){'0', -1, 1, 0, 0};
	store_header(file);
	char line[120];
	char* line_ptr;
	char* pos;
	Reg read = {'0', -1, -1, -1, -1, '$'}; // Standard values
	// +1 para pular o header do .csv
	fgets(line, sizeof(line), in);
	while (fgets(line, sizeof(line), in)) {
		line_ptr = line;
		// id
		pos = strsep(&line_ptr, ",");
		if (pos[0])
			read.id = atoi(pos);
		// idConn
		pos = strsep(&line_ptr, ",");
		if (pos[0])
			read.idConn = atoi(pos);
		// vel
		pos = strsep(&line_ptr, ",");
		if (pos[0])
			read.vel = atoi(pos);
		// unit
		pos = strsep(&line_ptr, "\n");
		if (pos[0])
			read.unit = pos[0];
		// printf("%d %d %d %c\n", read.id, read.idConn, read.vel, read.unit);
		store_reg(file, &read);
	}
	file->head.intact = '1';
	store_header(file);
}

// Abre o arquivo e puxa o cabeçalho, quando cabível
void open_file (popsFile* file, char mode[]) {
	file->file = fopen(file->name, mode);
	if (!file->file) {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
	if (strstr(mode, "w"))
		return;

	read_header(file);
	if (file->head.intact != '1') {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
}

// Lê o cabeçalho
void read_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fread(&file->head.intact,   sizeof(char), 1, file->file);
	fread(&file->head.stack,    sizeof(int) , 1, file->file);
	fread(&file->head.proxRRN,  sizeof(int) , 1, file->file);
	fread(&file->head.nDelRegs, sizeof(int) , 1, file->file);
	fread(&file->head.nPairs,   sizeof(int) , 1, file->file);
}

// Grava o cabeçalho
void store_header (popsFile* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.intact,   sizeof(char), 1, file->file);
	fwrite(&file->head.stack,    sizeof(int) , 1, file->file);
	fwrite(&file->head.proxRRN,  sizeof(int) , 1, file->file);
	fwrite(&file->head.nDelRegs, sizeof(int) , 1, file->file);
	fwrite(&file->head.nPairs,   sizeof(int) , 1, file->file);
}

// Apenas escreve os valores no registro
void write_reg (popsFile* file, Reg* reg) {
	fwrite(&reg->rm,     sizeof(char), 1, file->file);
	fwrite(&reg->stack,  sizeof(int) , 1, file->file);
	fwrite(&reg->id,     sizeof(int) , 1, file->file);
	fwrite(&reg->idConn, sizeof(int) , 1, file->file);
	fwrite(&reg->vel,    sizeof(int) , 1, file->file);
	fwrite(&reg->unit,   sizeof(char), 1, file->file);
}

// Atualiza um registro
void update_reg (popsFile* file, Reg* reg, int rrn) {
	fseek(file->file, HEADER_SIZE + REG_SIZE * rrn + sizeof(char) + sizeof(int), SEEK_SET);
	// id
	if (reg->id     == NO_FILTER_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->id,     sizeof(int) , 1, file->file);
	// idConn
	if (reg->idConn == NO_FILTER_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->idConn, sizeof(int) , 1, file->file);
	// vel
	if (reg->vel    == NO_FILTER_INT)
		fseek(file->file, sizeof(int), SEEK_CUR);
	else
		fwrite(&reg->vel,    sizeof(int) , 1, file->file);
	// unit
	if (reg->unit   == NO_FILTER_CHAR)
		fseek(file->file, sizeof(char), SEEK_CUR);
	else
		fwrite(&reg->unit,   sizeof(char), 1, file->file);
}

// Grava um novo registro
void store_reg (popsFile* file, Reg* neu) { // neu = new (alemão), mas sem keyword reservada
	int rrn = file->head.stack;
	file->head.nPairs++;
	if (rrn == -1)
		rrn = file->head.proxRRN++;
	fseek(file->file, HEADER_SIZE + REG_SIZE * rrn, SEEK_SET);
	if (file->head.stack != -1) {
		fseek(file->file, sizeof(char), SEEK_CUR); // Skip intact field
		fread(&file->head.stack, sizeof(int), 1, file->file);
		file->head.nDelRegs--;
		fseek(file->file, -1*(sizeof(char)+sizeof(int)), SEEK_CUR);
	}
	write_reg(file, neu);
}

// Remove registro
void remove_reg (popsFile* file, int rrn) {
	fseek(file->file, HEADER_SIZE + REG_SIZE * rrn, SEEK_SET);
	Reg rm = (Reg){'1', file->head.stack, -1, -1, -1, '$'};
	file->head.stack = rrn;
	file->head.nDelRegs++;
	file->head.nPairs--;
	write_reg(file, &rm);
}

void read_reg (Reg* reg) {
	*reg = (Reg){'0', -1, -1, -1, -1, '$'};
	char value[40];
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->id = atoi(value);
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->idConn = atoi(value);
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->vel = atoi(value);
	scanf("%s", value);
	if (!strstr(value, "NULO"))
		reg->unit = value[1]; // Just skip the 1st "
}

void print_reg (Reg* reg) {
	// id
	if (reg->id == -1)
		printf("NULO ");
	else
		printf("%d ", reg->id);
	// idConn
	if (reg->idConn == -1)
		printf("NULO ");
	else
		printf("%d ", reg->idConn);
	// vel
	if (reg->vel == -1)
		printf("NULO ");
	else
		printf("%d ", reg->vel);
	// unit
	if (reg->unit == '$')
		printf("NULO\n");
	else
		printf("\"%c\"\n", reg->unit);
}

void print_header (popsFile* file) {
	printf( "Intact:   \"%c\"\n"
		"Stack:    %d\n"
		"proxRRN:  %d\n"
		"nDelRegs: %d\n"
		"nPairs:   %d\n\n",
		file->head.intact,
		file->head.stack,
		file->head.proxRRN,
		file->head.nDelRegs,
		file->head.nPairs
	);
}
