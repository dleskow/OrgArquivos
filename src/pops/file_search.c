#include "headers/file_search.h"
#include "headers/index.h"

/*
 * Função: pops_search_by_field
 * Visão geral: Busca registros a partir de um filtro
 * Entradas: (popsFile*) do arquivo em questão, (popsReg*) do filtro e da atualização no registro (quando cabível) e (Action) da ação a ser realizada
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do arquivo ou, se utilizou o índice, fim do registro encontrado
 */
void pops_search_by_field (popsFile* file, popsReg* filter, popsReg* update, Action action) {
	bool any_register = false; // Para poder dizer "Registro Inexistente", se for o caso
	bool not_removed;          // Para saber se o registro não está removido
	popsReg current = {'0', 0, -1, -1, '$', '\0', '\0'};           // Registro lido

	// Caso em que o índice é útil
	if (filter->idPoPs != NO_FILTER_POPS_INT) {
		// Basta uma busca, pois todo idPoPs é único
		long long int offset = search_pops_index(file->index.index, filter);
		if (offset >= 0) {
			fseek(file->file, offset, SEEK_SET);
			any_register = true;
			// Obs.: nunca retorna registro removido, pois estes não são indexados: não precisa verificar o retorno da leitura
			not_removed = pops_reg_from_disk(file, &current, COMPLETE);

			// Verifica outros campos do filtro
			if (pops_filter_by_field(&current, filter)) {
				// Faz ação
				if (action != PRINT) // Se não é PRINT, precisa voltar ao início do registro
					fseek(file->file, -current.tamanhoRegistro, SEEK_CUR);
				pops_action_on_reg(file, &current, update, action, offset);
			}
		}

	// Se campo não está indexado, percorre o arquivo inteiro
	} else {
		// Posiciona no fim do header
		fseek(file->file, POPS_HEADER_SIZE, SEEK_SET);

		// Percorre o arquivo
		for (long long int pos = POPS_HEADER_SIZE; pos < file->head.proxByteOffset; pos += current.tamanhoRegistro) {
			// Pula o registro se removido
			bool not_removed = pops_reg_from_disk(file, &current, COMPLETE);
			if (!not_removed) // aka if (removed)
				continue;

			// Aplica filtro
			if (!pops_filter_by_field(&current, filter))
				continue;
			any_register = true;

			// Se é um registro selecionado, atua conforme requerido
			if (action != PRINT) // Se não é PRINT, precisa voltar ao início do registro
				fseek(file->file, -current.tamanhoRegistro, SEEK_CUR);
			pops_action_on_reg(file, &current, update, action, pos);
		}
	}

	// Encerra busca
	if (action == PRINT && !any_register)
		printf("Registro inexistente.\n");
}

/*
 * Função: pops_filter_by_field
 * Visão geral: Verifica se o registro está de acordo com um filtro
 * Entradas: (popsReg*) do registro em questão e (popsReg*) do filtro utilizado
 * Saída: (bool) -> false se o registro não está de acordo com o filtro
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
bool pops_filter_by_field (popsReg* reg, popsReg* filter) {
	// Todos: if (filtro_ativo && não_segue_o_filtro) then return false
	// idPoPs
	if (filter->idPoPs != NO_FILTER_POPS_INT && reg->idPoPs != filter->idPoPs)
		return false;

	// siglaPais
	if (filter->siglaPais[0] != NO_FILTER_POPS_CHAR && strncmp(reg->siglaPais, filter->siglaPais, 2))
		return false;

	// nomePoPs
	if (filter->nomePoPs[0] != NO_FILTER_POPS_CHAR && strcmp(reg->nomePoPs, filter->nomePoPs))
		return false;

	// nomePais
	if (filter->nomePais[0] != NO_FILTER_POPS_CHAR && strcmp(reg->nomePais, filter->nomePais))
		return false;
	return true;
}

/*
 * Função: pops_action_on_reg
 * Visão geral: Faz uma ação sobre o registro buscado
 * Entradas: (popsFile*) com os arquivos, (popsReg*) do registro encontrado e da atualização a ser feita (quando cabível), (Action) da ação a ser realizada e (long long int) da posição atual no arquivo
 * Saída: (bool) -> false se o registro não está de acordo com o filtro
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: início do registro encontrado
 * Posição do cursor no arquivo após uso: fim do registro encontrado (necessário para a busca sequencial)
 */
void pops_action_on_reg (popsFile* file, popsReg* current, popsReg* update, Action action, long long int offset) {
	// Não precisa verificar se o índice está aberto, pois já é uma condição da entrada (que sempre fornece o índice)
	switch (action) {
	case DELETE:
		remove_pops_reg(file, offset);
		remove_pops_index(file->index.index, current);
		break;
	case PRINT:
		print_pops_reg(current, POPS_NORMAL);
		break;
	case UPDATE: {
		// Se for mudar o índice, já remove o registro dele
		if (update->idPoPs != NO_FILTER_POPS_INT)
			remove_pops_index(file->index.index, current);
		update_pops_reg(current, update);

		// Se precisar de mais espaço, remove e reinsere
		if (update->tamanhoRegistro > current->tamanhoRegistro) {
			int old_size = current->tamanhoRegistro;
			remove_pops_reg(file, offset);

			// Se já removeu, não remover de novo
			if (update->idPoPs == NO_FILTER_POPS_INT)
				remove_pops_index(file->index.index, current);

			// Guarda posição da busca
			current->tamanhoRegistro = update->tamanhoRegistro;
			insert_pops_reg(file, current); // Já atualiza também o índice

			// Retorna fim do registro antigo
			fseek(file->file, offset +old_size, SEEK_SET); 
			// Volta para não afetar a busca
			current->tamanhoRegistro = old_size;

		// Senão, só atualiza
		} else {
			pops_reg_to_disk(file, current);
			// Se removeu, recolocar no índice
			if (update->idPoPs != NO_FILTER_POPS_INT)
				insert_pops_index(file->index.index, current, offset);
		}
		break;
	}
	default:
		printf("Congrats, dear programmer\nYou did something wrong\n");
		exit(0);
		break;
	}
}

/*
 * Função: read_pops_fields
 * Visão geral: Lê filtros passados pelo stdin para um (popsReg) de filtro
 * Entradas: (popsReg*) do registro de destino
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void read_pops_fields (popsReg* reg) {
	int n;
	scanf("%d", &n);
	char field[40], value[MAX_CAMPOS_VARIAVEIS];
	for (int i = 0; i < n; i++) {
		scanf("%40s", field);
		// idPoPs
		if (strstr(field, "idPoPs")) {
			scanf("%s", value);
			if (strstr(value, "NULO")) // Mas nunca deve acontecer; idPoPs não pode ser nulo
				reg->idPoPs = -1; // If not set, set to -1
			else
				reg->idPoPs = atoi(value);

		// siglaPais
		} else if (strstr(field, "siglaPais")) {
			ScanQuoteString(reg->siglaPais);
			if (reg->siglaPais[0] == '\0')
				strcpy(reg->siglaPais, "$$"); // If not set, set to $$

		// nomePoPs
		} else if (strstr(field, "nomePoPs")) {
			ScanQuoteString(reg->nomePoPs);

		// nomePais
		} else if (strstr(field, "nomePais")) {
			ScanQuoteString(reg->nomePais);
		}
	}
}
