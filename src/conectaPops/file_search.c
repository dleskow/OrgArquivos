#include "headers/file_search.h"

/*
 * Função: conn_search_by_field
 * Visão geral: Busca registros a partir de um filtro
 * Entradas: (conectaPopsFile*) do arquivo em questão, (conectaPopsReg*) do filtro e da atualização no registro (quando cabível) e (Action) da ação a ser realizada
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do arquivo
 */
void conn_search_by_field (conectaPopsFile* file, conectaPopsReg* filter, conectaPopsReg* update, Action action) {
	fseek(file->file, CONECTA_HEADER_SIZE, SEEK_SET);
	conectaPopsReg current;
	bool any_register = false;
	for (int i = 0; i < file->head.proxRRN; i++) {
		// Lê registro e verifica remoção
		bool not_removed = conn_reg_from_disk(file, &current);
		if (!not_removed) // aka if (removed)
			continue;

		// Verifica se é selecionado
		if (!conn_filter_by_field(&current, filter))
			continue;
		any_register = true;

		// Posiciona corretamente o cursor
		if (action != PRINT)
			fseek(file->file, -CONECTA_REG_SIZE, SEEK_CUR);

		// Realiza a ação
		switch (action) {
		case DELETE:
			remove_conn_reg(file, i);
			break;
		case PRINT:
			print_conn_reg(&current, CONN_NORMAL);
			break;
		case UPDATE:
			update_conn_reg(file, update);
			break;
		default:
			printf("Congrats, dear programmer\nYou did something wrong\n");
			exit(0);
			break;
		}
	}

	// Encerra busca
	if (action == PRINT && !any_register)
		printf("Registro inexistente\n");
}

/*
 * Função: conn_filter_by_field
 * Visão geral: Verifica se o registro está de acordo com um filtro
 * Entradas: (conectaPopsReg*) do registro em questão e (conectaPopsReg*) do filtro utilizado
 * Saída: (bool) -> false se o registro não está de acordo com o filtro
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
bool conn_filter_by_field (conectaPopsReg* reg, conectaPopsReg* filter) {
	// id
	if (filter->idPoPs != NO_FILTER_CONN_INT && reg->idPoPs != filter->idPoPs)
		return false;
	// idPoPsConectado
	if (filter->idPoPsConectado != NO_FILTER_CONN_INT && reg->idPoPsConectado != filter->idPoPsConectado)
		return false;
	// velocidade
	if (filter->velocidade != NO_FILTER_CONN_INT && reg->velocidade != filter->velocidade)
		return false;
	// unidadeMedida
	if (filter->unidadeMedida != NO_FILTER_CONN_CHAR && reg->unidadeMedida != filter->unidadeMedida)
		return false;
	return true;
}

/*
 * Função: read_conn_fields
 * Visão geral: Lê filtros passados pelo stdin para um (conectaPopsReg) de filtro
 * Entradas: (conectaPopsReg*) do registro de destino
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void read_conn_fields (conectaPopsReg* reg) {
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

/*
 * Função: pops_search_by_RRN
 * Visão geral: Busca registro a partir de um RRN
 * Entradas: (conectaPopsFile*) do arquivo em questão, (int) do RRN do registro buscado e (Action) da ação a ser realizada (apenas print implementada, por conta das especificações do trabalho)
 * Saída: --
 * Escreve em disco: -- (apenas print implementada, por conta das especificações do trabalho)
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do registro buscado
 */
void conn_search_by_RRN (conectaPopsFile* file, int rrn, Action action) {
	// Verifica que o RRN existe
	if (rrn >= file->head.proxRRN) {
		printf("Registro inexistente.\n");
		return;
	}

	// Posiciona cursor
	fseek(file->file, CONECTA_HEADER_SIZE + CONECTA_REG_SIZE * rrn, SEEK_SET);

	// Lê registro
	conectaPopsReg current;
	bool not_removed = conn_reg_from_disk(file, &current);
	if (!not_removed) // aka if (removed)
		printf("Registro inexistente.\n");
	else switch (action) {
		case PRINT:
			print_conn_reg(&current, CONN_NORMAL);
			break;
		defaul:
			printf("Congrats, dear programmer\nYou did something wrong\n");
			exit(0);
			break;
		}
}
