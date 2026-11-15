#include "headers/file_search.h"
#include "headers/index.h"

/*
 * Coordena buscas e ações utilizando a mesma AVL durante o lote.
 * Entrada: arquivo PoPs (levando em conta que ele e seu índice já estão abertos) e quantidade de buscas
 * Saída: imprime as buscas ou grava o índice após as remoções.
 * Os arquivos permanecem abertos para que o chamador possa fechá-los.
 */
void pops_searches (popsFile* file, int searches, Action action) {
    AVL tree = load_index_tree(&file->index); // Constrói a árvore a partir do arquivo de índice

    if (tree == NULL) { // Verifica se a árvore carregou corretamente
        printf("Falha no processamento do arquivo.\n");
        exit(0);
    }

    // Criação do filtro padrão (vazio)
    popsReg empty_filter = {'0', NO_FILTER_POPS_INT, -1, NO_FILTER_POPS_INT, {NO_FILTER_POPS_CHAR}, {NO_FILTER_POPS_CHAR}, {NO_FILTER_POPS_CHAR}};

    // Mantém o índice inconsistente enquanto as remoções estão em andamento.
    if (action == DELETE) {
        file->index.head.status = '0';
        store_index_header(&file->index);
    }

    for (int i = 0; i < searches; i++) {
        popsReg filter = empty_filter;
        read_pops_fields(&filter);
        pops_search_by_field(file, &filter, NULL, action, tree);
		if (action == PRINT)
			printf("\n");
    }

    // Salva a AVL no arquivo de índice
    if (action == DELETE || action == UPDATE || action == INSERTION)
        store_pops_index(file, tree);

	// Libera a árvore
    freeAVL(tree);
}

void pops_search_by_field (popsFile* file, popsReg* filter, popsReg* update, Action action, AVL tree) {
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
	if (tree != NULL && filter->idPoPs != NO_FILTER_POPS_INT) { // Verifica se a árvore é válida e se existe filtro
		// Basta uma busca, pois todo idPoPs é único
		long long int offset = search_pops_index(tree, filter->idPoPs);
		if (offset >= 0) {
			// ALTERADO: lê o registro na posição retornada pela consulta à AVL.
			fseek(file->file, offset, SEEK_SET);
			not_removed = pops_reg_from_disk(file, &current, COMPLETE);

			if (not_removed && pops_filter_by_field(&current, filter)) {
				any_register = true;
				if (action != PRINT)
					fseek(file->file, offset, SEEK_SET);
				pops_action_on_reg(file, &current, update, action, offset, tree);
			}
		}
	} else { // Se campo não indexado, percorre o arquivo inteiro
		// Posiciona no início do arquivo
		fseek(file->file, POPS_HEADER_SIZE, SEEK_SET);

		// Percorre o arquivo
		for (long long int pos = POPS_HEADER_SIZE; pos < file->head.proxByteOffset; pos += current.tamanhoRegistro) {
// DEBUG: printf("Searching...\n");
// DEBUG: printf("Now: %d (pos=%d)\n", (int)ftell(file->file), pos);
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
			pops_action_on_reg(file, &current, update, action, pos, tree);
		}
	}

	// Encerra busca
	if (action == PRINT && !any_register)
		printf("Registro inexistente.\n");
}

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

// ALTERADO: usa a mesma AVL nas exclusões do registro e da chave indexada.
void pops_action_on_reg (popsFile* file, popsReg* current, popsReg* update, Action action, long long int offset, AVL tree) {
	// Não precisa verificar se o índice está aberto, já é uma condição da entrada (que sempre fornece o índice)
	switch (action) {
	case DELETE:
		remove_pops_reg(file, offset);
		remove_pops_index(tree, current->idPoPs);
		break;
	case PRINT:
		print_pops_reg(current);
		break;
	case INSERTION:
		insert_pops_index(tree, current->idPoPs, offset);
		break;
	case UPDATE: {
		update_pops_reg(current, update);
// DEBUG: printf("MERGED:\n");
// DEBUG: printf("\t");
// DEBUG: print_pops_reg(current);
		// Se precisar de mais espaço, remove e reinsere
		if (update->tamanhoRegistro > current->tamanhoRegistro) {
			int old_size = current->tamanhoRegistro;
// DEBUG: printf("Had to delete and reinsert... (%d -> %d)\n", current->tamanhoRegistro, update->tamanhoRegistro);
// DEBUG: printf("Now: %d (pos=%d)\n", (int)ftell(file->file), offset);
			remove_pops_reg(file, offset);
			// Guarda posição da busca
			current->tamanhoRegistro = update->tamanhoRegistro;
			insert_pops_reg(file, current);
			// Retorna fim do registro antigo
			fseek(file->file, offset +old_size, SEEK_SET); 
			// Volta para não afetar a busca
			current->tamanhoRegistro = old_size;
			// TODO: ajeitar no índice (cuidado para não ajeitar aqui e no insert_pops_reg)
			update_pops_index(file);
		// Senão, só atualiza
		} else {
			pops_reg_to_disk(file, current);
			// TODO: ajeitar no índice
			if (update->idPoPs != NO_FILTER_POPS_INT)
				update_pops_index(file);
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
 * Função: pops_reg_from_disk
 * Visão geral: Lê registro do disco para a RAM
 * Entradas: (popsFile*) do arquivo, (popsReg*) do registro de destino
 * Saída: (bool) -> false se registro removido
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: início do registro de origem
 * Posição do cursor no arquivo após uso: fim do registro lido
 */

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

		// Lida com os separadores das strings
		string = strsep(&buffer_ptr, "|");
		strcpy(read->nomePoPs, string); // Sem perigo de BOF, porque restringimos as strings MAX_CAMPOS_VARIAVEIS já na entrada
		string = strsep(&buffer_ptr, "|");
		strcpy(read->nomePais, string);
	}

	return true;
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
