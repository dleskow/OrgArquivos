#include "headers/file_io.h"

// Inserção no arquivo
void create_file (FILE* in, popsFile* file) {
	file->head = (Header){'0', -1, 0, 0, 0};
	store_header(file);
	char line[120];
	char* line_ptr;
	Reg read;
	read.rm = '0';
	read.stack = -1;
	// +1 para pular o header
	fgets(line, sizeof(line), in);
	while (fgets(line, sizeof(line), in)) {
		line_ptr = line;
		read.id = atoi(strsep(&line_ptr, ";"));     // If error, set to -1
		read.idConn = atoi(strsep(&line_ptr, ";")); // If error, set to -1
		read.vel = atoi(strsep(&line_ptr, ";"));    // If error, set to -1
		read.unit = strsep(&line_ptr, ";")[0];      // If error, set to '$'
		printf("%d %d %d %c\n", read.id, read.idConn, read.vel, read.unit);
		store_reg(file, &read);
	}
	file->head.intact = '1';
	store_header(file);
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

// Grava um novo registro
void store_reg (popsFile* file, Reg* neu) { // neu = new (alemão), mas sem keyword reservada
	int rrn = file->head.stack;
	file->head.nPairs++;
	if (rrn == -1)
		rrn = file->head.proxRRN++;
	fseek(file->file, HEADER_SIZE + REG_SIZE*rrn, SEEK_SET);
	if (file->head.stack != -1) {
		fseek(file->file, sizeof(char), SEEK_CUR);
		fread(&file->head.stack, sizeof(int), 1, file->file);
		file->head.nDelRegs--;
		fseek(file->file, -1*(sizeof(char)+sizeof(int)), SEEK_CUR);
	}
	fwrite(&neu->rm,     sizeof(char), 1, file->file);
	fwrite(&neu->stack,  sizeof(int) , 1, file->file);
	fwrite(&neu->id,     sizeof(int) , 1, file->file);
	fwrite(&neu->idConn, sizeof(int) , 1, file->file);
	fwrite(&neu->vel,    sizeof(int) , 1, file->file);
	fwrite(&neu->unit,   sizeof(char), 1, file->file);
}

// Remoção de registros
