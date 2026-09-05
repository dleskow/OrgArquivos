#include "headers/file_search.h"

// Busca por campo
void search_by_field (popsFile* file, Reg* filter, Reg* update, Action action) {
	if (action == DELETE || action == UPDATE) {
		file->head.intact = '0';
		store_header(file);
	}
	fseek(file->file, HEADER_SIZE, SEEK_SET);
	Reg current;
	bool any_register = false;
	for (int i = 0; i < file->head.proxRRN-1; i++) {
		fread(&current.rm,     sizeof(char), 1, file->file);
		if (current.rm == '1') {
			fseek(file->file, REG_SIZE-sizeof(char), SEEK_CUR);
			continue;
		}
		fseek(file->file, sizeof(int), SEEK_CUR); // Skips stack
		fread(&current.id,     sizeof(int) , 1, file->file);
		fread(&current.idConn, sizeof(int) , 1, file->file);
		fread(&current.vel,    sizeof(int) , 1, file->file);
		fread(&current.unit,   sizeof(char), 1, file->file);
		if (!filter_by_field(&current, filter))
			continue;
		any_register = true;
		switch (action) {
		case DELETE:
			remove_reg(file, i);
			break;
		case PRINT:
			print_reg(&current);
			break;
		case UPDATE:
			update_reg(file, update, i);
			break;
		defaul:
			printf("Congrats, dear programmer\nYou did something wrong\n");
			exit(0);
			break;
		}
	}
	if (action == PRINT && !any_register)
		printf("Registro inexistente\n");
	if (action == DELETE || action == UPDATE) {
		file->head.intact = '1';
		store_header(file);
	}
}

bool filter_by_field (Reg* reg, Reg* filter) {
	// id
	if (filter->id != NO_FILTER_INT && reg->id != filter->id)
		return false;
	// idConn
	if (filter->idConn != NO_FILTER_INT && reg->idConn != filter->idConn)
		return false;
	// vel
	if (filter->vel != NO_FILTER_INT && reg->vel != filter->vel)
		return false;
	// unit
	if (filter->unit != NO_FILTER_CHAR && reg->unit != filter->unit)
		return false;
	return true;
}

void read_fields (Reg* reg) {
	int n;
	scanf("%d", &n);
	char field[40], value[40];
	for (int i = 0; i < n; i++) {
		scanf("%s%s", field, value);
		if (strstr(field, "vel")) {
			if (strstr(value, "NULO"))
				reg->vel = -1; // If not set, set to -1
			else
				reg->vel = atoi(value);
		} else if (strstr(field, "unid")) {
			if (strstr(value, "NULO"))
				reg->unit = '$'; // If not set, set to $
			else
				reg->unit = value[1]; // Just skip the 1st "
		} else if (strstr(field, "Conec")) {
			if (strstr(value, "NULO"))
				reg->idConn = -1; // If not set, set to -1
			else
				reg->idConn = atoi(value);
		} else if (strstr(field, "id")) {
			if (strstr(value, "NULO"))
				reg->id = -1; // If not set, set to -1
			else
				reg->id = atoi(value);
		}
	}
}

// Busca por RRN
void search_by_RRN (popsFile* file, int rrn, Action action) {
//	if (action == DELETE) {
//		file->head.intact = '0';
//		store_header(file);
//	}
	if (rrn >= file->head.proxRRN) {
		printf("Registro inexistente.\n");
		return;
	}
	fseek(file->file, HEADER_SIZE + REG_SIZE * rrn, SEEK_SET);
	Reg reg;
	fread(&reg.rm    , sizeof(char) , 1, file->file);
	if (reg.rm == '1')
		printf("Registro inexistente.\n");
	else switch (action) {
		case PRINT:
			fseek(file->file, sizeof(int), SEEK_CUR); // Skips stack
			fread(&reg.id,     sizeof(int) , 1, file->file);
			fread(&reg.idConn, sizeof(int) , 1, file->file);
			fread(&reg.vel,    sizeof(int) , 1, file->file);
			fread(&reg.unit,   sizeof(char), 1, file->file);
			print_reg(&reg);
			break;
		defaul:
			printf("Congrats, dear programmer\nYou did something wrong\n");
			exit(0);
			break;
		}
//	if (action == DELETE) {
//		file->head.intact = '1';
//		store_header(file);
//	}
}
