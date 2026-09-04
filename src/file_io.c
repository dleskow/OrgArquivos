#include "headers/file_io.h"

// Inserção no arquivo
void create_file (FILE* in, popsFile* file) {
	file->head = (Header){'0', -1, 0, 0, 0};
	store_header(file);
	char line[120];
	char* line_ptr;
	char* pos;
	Reg read;
	read.rm = '0';
	read.stack = -1;
	// +1 para pular o header
	fgets(line, sizeof(line), in);
	while (fgets(line, sizeof(line), in)) {
		line_ptr = line;
		// id
		pos = strsep(&line_ptr, ";");
		if (pos[0])
			read.id = atoi(pos);
		else
			read.id = -1; // If not set, set to -1
		// idConn
		pos = strsep(&line_ptr, ";");
		if (pos[0])
			read.idConn = atoi(pos);
		else
			read.idConn = -1; // If not set, set to -1
		// vel
		pos = strsep(&line_ptr, ";");
		if (pos[0])
			read.vel = atoi(pos);
		else
			read.vel = -1; // If not set, set to -1
		// unit
		pos = strsep(&line_ptr, "\n");
		if (pos[0])
			read.unit = pos[0];
		else
			read.unit = '$'; // If not set, set to '$'
		// printf("%d %d %d %c\n", read.id, read.idConn, read.vel, read.unit);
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

void remove_reg (popsFile* file, int rrn) {
	// Ignore, just for the compiler
	if (rrn < 0)
		file->head.intact = '0';
	return;
}

void look_whole_file (popsFile* file, Reg* filter, Action action) {
	if (action == DELETE) {
		file->head.intact = '0';
		store_header(file);
	}
	fseek(file->file, HEADER_SIZE, SEEK_SET);
	char rm;
	Reg current;
	for (int i = 0; i < file->header.proxRRN; i++) {
		fread(&current.rm    , sizeof(char), 1, file->file);
		fread(&current.stack , sizeof(int) , 1, file->file);
		fread(&current.id    , sizeof(int) , 1, file->file);
		fread(&current.idConn, sizeof(int) , 1, file->file);
		fread(&current.vel   , sizeof(int) , 1, file->file);
		fread(&current.unit  , sizeof(char), 1, file->file);
		if (current.rm == '1' || !filter_by_fields(&current, filter))
			continue;
		switch (action) {
		case DELETE:
			remove_reg(file, i);
			break;
		case PRINT:
			print_reg(&current);
			break;
		defaul:
			printf("Congrats, dear programmer\nYou did something wrong\n");
			exit(0);
			break;
		}
	}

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

// Remoção de registros
