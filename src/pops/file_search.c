#include "headers/file_search.h"
#include "headers/index.h"

// Busca por campo
void pops_search_by_field (popsFile* file, popsReg* filter, popsReg* update, Action action) {
	// TODO: Verificar corretude do status a todo momento: fazer isso na main, por causa das que usam loops
	/*
	if (action == DELETE || action == UPDATE) {
		file->head.status = '0';
		store_pops_header(file);
	}
	*/
	bool any_register = false; // Para poder dizer "Registro Inexistente", se for o caso
	bool not_removed;          // Para saber se o registro não está removido
	popsReg current;           // Registro lido
	// Caso em que o índice é útil
	if (filter->idPoPs != NO_FILTER_POPS_INT) {
		// Basta uma busca, pois todo idPoPs é único
		long long int offset = search_pops_index(file, filter->idPoPs);
		if (offset >= 0) {
			fseek(file->file, offset, SEEK_SET);
			any_register = true;
			// Obs.: nunca retorna registro removido, pois estes não são indexados: não precisa verificar o retorno da leitura
			not_removed = pops_reg_from_disk(file, &current);
			pops_action_on_reg(file, &current, update, action);
		}
	} else { // Se campo não indexado, percorre o arquivo inteiro
		// Posiciona no início do arquivo
		fseek(file->file, POPS_HEADER_SIZE, SEEK_SET);

		// Percorre o arquivo
		for (long long int pos = POPS_HEADER_SIZE; pos < file->head.proxByteOffset; pos += current.tamanhoRegistro) {
			// Pula o registro se removido
			bool not_removed = pops_reg_from_disk(file, &current);
			if (!not_removed) // aka if (removed)
				continue;

			// Aplica filtro
			if (!pops_filter_by_field(&current, filter))
				continue;
			any_register = true;

			// Se é um registro selecionado, atua conforme requerido
			pops_action_on_reg(file, &current, update, action);
		}
	}

	// Encerra busca
	if (action == PRINT && !any_register)
		printf("Registro inexistente\n");
	/*
	if (action == DELETE || action == UPDATE) {
		file->head.status = '1';
		store_pops_header(file);
	}
	*/
}

bool pops_filter_by_field (popsReg* reg, popsReg* filter) {
	// id
	if (filter->idPoPs != NO_FILTER_POPS_INT && reg->idPoPs != filter->idPoPs)
		return false;
	// idPoPsConectado
	if (filter->siglaPais[0] != NO_FILTER_POPS_CHAR && strncmp(reg->siglaPais, filter->siglaPais, 2))
		return false;
	// velocidade
	if (filter->nomePoPs[0] != NO_FILTER_POPS_CHAR && strcmp(reg->nomePoPs, filter->nomePoPs))
		return false;
	// unidadeMedida
	if (filter->nomePais[0] != NO_FILTER_POPS_CHAR && strcmp(reg->nomePais, filter->nomePais))
		return false;
	return true;
}

void pops_action_on_reg (popsFile* file, popsReg* current, popsReg* update, Action action) {
	// Não precisa verificar se o índice está aberto, já é uma condição da entrada (que sempre fornece o índice)
	switch (action) {
	case DELETE:
		// TODO: remove comment
//		remove_pops_reg(file);
		remove_pops_index(file);
		break;
	case PRINT:
		print_pops_reg(current);
		break;
	case UPDATE:
		// TODO: remove comment
//		update_pops_reg(file, update, i);
		if (update->idPoPs != NO_FILTER_POPS_INT)
			update_pops_index(file);
		break;
	default:
		printf("Congrats, dear programmer\nYou did something wrong\n");
		exit(0);
		break;
	}
}

bool pops_reg_from_disk (popsFile* file, popsReg* read, Read_Mode mode) {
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

	if (mode == COMPLETE) { // Modo de uso da função para leitura completa do registro. Caso contrário, lê apenas o essencial para indexar.
		fread(&read->siglaPais, sizeof(char), 2, file->file);
		// Campos de tamanho variável
		char buffer[2 * MAX_CAMPOS_VARIAVEIS];
		char* buffer_ptr = buffer;
		char* string;
		fread(&buffer, read->tamanhoRegistro -2*sizeof(int) -3*sizeof(char) -sizeof(long long int) , 1, file->file);
		string = strsep(&buffer_ptr, "|");
		strcpy(read->nomePoPs, string); // Sem perigo de BOF, porque restringimos as strings MAX_CAMPOS_VARIAVEIS já na entrada
		string = strsep(&buffer_ptr, "|");
		strcpy(read->nomePais, string);
	}

	return true;
}

/*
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
