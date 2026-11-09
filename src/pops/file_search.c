#include "headers/file_search.h"

/*
// Busca por campo
void pops_search_by_field (popsFile* file, popsReg* filter, popsReg* update, Action action) {
	if (action == DELETE || action == UPDATE) {
		file->head.status = '0';
		store_pops_header(file);
	}
	fseek(file->file, CONECTA_HEADER_SIZE, SEEK_SET);
	popsReg current;
	bool any_register = false;
	for (int i = 0; i < file->head.proxRRN; i++) {
		fread(&current.removido,        sizeof(char), 1, file->file);
		if (current.removido == '1') {
			fseek(file->file, CONECTA_REG_SIZE-sizeof(char), SEEK_CUR);
			continue;
		}
		fseek(file->file, sizeof(int), SEEK_CUR); // Skips encadeamentoPilha
		fread(&current.idPoPs,          sizeof(int) , 1, file->file);
		fread(&current.idPoPsConectado, sizeof(int) , 1, file->file);
		fread(&current.velocidade,      sizeof(int) , 1, file->file);
		fread(&current.unidadeMedida,   sizeof(char), 1, file->file);
		if (!pops_filter_by_field(&current, filter))
			continue;
		any_register = true;
		switch (action) {
		case DELETE:
			remove_pops_reg(file, i);
			break;
		case PRINT:
			print_pops_reg(&current);
			break;
		case UPDATE:
			update_pops_reg(file, update, i);
			break;
		default:
			printf("Congrats, dear programmer\nYou did something wrong\n");
			exit(0);
			break;
		}
	}
	if (action == PRINT && !any_register)
		printf("Registro inexistente\n");
	if (action == DELETE || action == UPDATE) {
		file->head.status = '1';
		store_pops_header(file);
	}
}

bool pops_filter_by_field (popsReg* reg, popsReg* filter) {
	// id
	if (filter->idPoPs != NO_FILTER_INT && reg->idPoPs != filter->idPoPs)
		return false;
	// idPoPsConectado
	if (filter->idPoPsConectado != NO_FILTER_INT && reg->idPoPsConectado != filter->idPoPsConectado)
		return false;
	// velocidade
	if (filter->velocidade != NO_FILTER_INT && reg->velocidade != filter->velocidade)
		return false;
	// unidadeMedida
	if (filter->unidadeMedida != NO_FILTER_CHAR && reg->unidadeMedida != filter->unidadeMedida)
		return false;
	return true;
}

void read_pops_fields (popsReg* reg) {
	int n;
	scanf("%d", &n);
	char field[40], value[40];
	for (int i = 0; i < n; i++) {
		scanf("%s%s", field, value);
		if (strstr(field, "vel")) {
			if (strstr(value, "NULO"))
				reg->velocidade = -1; // If not set, set to -1
			else
				reg->velocidade = atoi(value);
		} else if (strstr(field, "unid")) {
			if (strstr(value, "NULO"))
				reg->unidadeMedida = '$'; // If not set, set to $
			else
				reg->unidadeMedida = value[1]; // Just skip the 1st "
		} else if (strstr(field, "Conec")) {
			if (strstr(value, "NULO"))
				reg->idPoPsConectado = -1; // If not set, set to -1
			else
				reg->idPoPsConectado = atoi(value);
		} else if (strstr(field, "id")) {
			if (strstr(value, "NULO"))
				reg->idPoPs = -1; // If not set, set to -1
			else
				reg->idPoPs = atoi(value);
		}
	}
}

// Busca por RRN
void pops_search_by_RRN (popsFile* file, int rrn, Action action) {
//	if (action == DELETE) {
//		file->head.status = '0';
//		store_pops_header(file);
//	}
	if (rrn >= file->head.proxRRN) {
		printf("Registro inexistente.\n");
		return;
	}
	fseek(file->file, CONECTA_HEADER_SIZE + CONECTA_REG_SIZE * rrn, SEEK_SET);
	popsReg reg;
	fread(&reg.removido    , sizeof(char) , 1, file->file);
	if (reg.removido == '1')
		printf("Registro inexistente.\n");
	else switch (action) {
		case PRINT:
			fseek(file->file,           sizeof(int), SEEK_CUR); // Skips encadeamentoPilha
			fread(&reg.idPoPs,          sizeof(int) , 1, file->file);
			fread(&reg.idPoPsConectado, sizeof(int) , 1, file->file);
			fread(&reg.velocidade,      sizeof(int) , 1, file->file);
			fread(&reg.unidadeMedida,   sizeof(char), 1, file->file);
			print_pops_reg(&reg);
			break;
		defaul:
			printf("Congrats, dear programmer\nYou did something wrong\n");
			exit(0);
			break;
		}
//	if (action == DELETE) {
//		file->head.status = '1';
//		store_pops_header(file);
//	}
}
*/
