#include "headers/index.h"
#include "headers/file_io.h"

/*
 * Função: create_pops_index
 * Visão geral: Cria índice do arquivo pops
 * Entrada1: (popsFile*) do arquivo pops (fonte)
 * Entrada2: (indexFile*) do arquivo de índice (destino)
 * Saída: (void)
 * Escreve em disco: Escreve o header do arquivo pops, o header do arquivo de índice e os N pares índices/byte offset
 * Posição do cursor no arquivo após uso: fim do arquivo
 */
void create_pops_index (popsFile* pops_file, indexFile* index_file) {
	// Inicia arquivo
	index_file->head = (indexHeader){'0'};
	store_index_header(index_file);

	popsReg curPoPs;           // Registro a ser lido 
	indexReg curIndex;         // Registro de índice a ser escrito
	
	fseek(pops_file->file, POPS_HEADER_SIZE, SEEK_SET);
	
	while() {
		fseek(file->file, offset, SEEK_SET);
	}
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

	// Acaba de mexer no arquivo
	index_file->head.status = '1';
	store_index_header(index_file);
	return;
}

long long int search_pops_index (popsFile* file, int idPoPs) {
	return 0;
}

void insert_pops_index (popsFile* file) {
	return;
}

void remove_pops_index (popsFile* file) {
	return;
}

void update_pops_index (popsFile* file) {
	return;
}

void store_pops_index (popsFile* file) {
	return;
}

