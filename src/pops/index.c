#include "headers/index.h"

/*
 * Função: open_pops_index_file
 * Visão geral: Abre o arquivo de índice no modo de operação pedido
 * Entradas: (popsIndex*) do índice a ser utilizado
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: -- (abre o arquivo)
 * Posição do cursor no arquivo após uso: fim do cabeçalho
 */
void open_pops_index_file (popsIndex* file, char mode[]) {
	// Abre arquivo de index
	file->file = fopen(file->name, mode);
	if (!file->file) {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}

	// Se você vai só escrever nele, então não precisa ler o header
	if (strstr(mode, "w"))
		return;

	// Se vai ler, verifica integridade
	read_pops_index_header(file);
	if (file->head.status != '1') {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
}

/*
 * Função: create_pops_index
 * Visão geral: Cria o índice na RAM a partir do arquivo de registros .bin
 * Entradas: (popsFile*) com os arquivos
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: -- (abre o arquivo)
 * Posição do cursor no arquivo após uso: -- (fecha o arquivo)
 */
void create_pops_index (popsFile* file) {
	// Abre arquivo com os registros
	open_pops_file(file, "rb"); // Posiciona cursor no fim do cabeçalho

	// Cria o índice
	// Inicializa árvore
	file->index.index = createAVL();
	if (!file->index.index) { // Somente se falha no malloc
		printf("Falha na criação do índice.\n");
		exit(0);
	}

	// Percorre os registros e vai adicionando à árvore
	popsReg current;    // Registro atual
	popsIndexReg entry; // Índice de entrada correspondente
	AVL* tree = &file->index.index; // Por clareza, um alias
	for (long long int pos = POPS_HEADER_SIZE; pos < file->head.proxByteOffset; pos += current.tamanhoRegistro) {

		// Pula o registro se removido
		bool not_removed = pops_reg_from_disk(file, &current, INDEX);
		if (!not_removed) // aka if (removed)
			continue;

		// Adiciona a entrada à AVL
		entry = (popsIndexReg){current.idPoPs, pos};
		if (add2AVL(*tree, &(*tree)->root, entry) != AVL_SUCCESS) { // Checa se a inserção funcionou
			printf("Something weird happened with your tree...\n");
			exit(0);
		}
		(*tree)->avlSize++;
	}

	// Fecha o arquivo
	fclose(file->file);
}

/*
 * Função: load_pops_index
 * Visão geral: Cria o índice na RAM a partir do arquivo de índice
 * Entradas: (popsFile*) com o arquivo e índice que será utilizado
 * !! -> Requisitos: popsFile já aberto, para saber quantos registros esperar
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: -- (abre o arquivo)
 * Posição do cursor no arquivo após uso: -- (fecha o arquivo)
 */
void load_pops_index (popsFile* file) {
	// Abre o arquivo
	open_pops_index_file(&file->index, "rb");

	// Cria o índice
	// Inicializa árvore
	file->index.index = createAVL();
	if (!file->index.index) { // Somente se falha no malloc
		printf("Falha na criação do índice.\n");
		exit(0);
	}

	// Percorre os registros e vai adicionando à árvore
	popsIndexReg entry; // Índice atual
	AVL* tree = &file->index.index; // Por clareza, um alias
	for (int i = 0; i < file->head.nroPoPs; i++) { // Não verifica EOF porque, se ambos os arquivos estão intactos, então estão sintonizados
		fread(&entry.idPoPs,     sizeof(int),           1, file->index.file);
		fread(&entry.byteOffset, sizeof(long long int), 1, file->index.file);

		// Adiciona a entrada à AVL
		if (add2AVL(*tree, &(*tree)->root, entry) != AVL_SUCCESS) { // Checa se a inserção funcionou
			printf("Something weird happened with your tree...\n");
			exit(0);
		}
		(*tree)->avlSize++;
	}

	// Fecha o arquivo
	fclose(file->index.file);
}

/*
 * Função: save_pops_index
 * Visão geral: Salva o índice da RAM no disco
 * Entradas: (popsIndex*) com o índice completo
 * Saída: --
 * Escreve em disco: Índice inteiro
 * Posição do cursor no arquivo requerida antes do uso: -- (abre o arquivo)
 * Posição do cursor no arquivo após uso: -- (fecha o arquivo)
 */
void save_pops_index (popsIndex* file) {
	open_pops_index_file(file, "wb");

	// Inicializa o arquivo e grava o cabeçalho como inconsistente
	file->head.status = '0';
	store_pops_index_header(file);

	// Percorre a AVL In-Order e verifica que deu tudo certo
	if (!save_pops_index_tree(file->index->root, file)) {
		printf("Something weird happened with your tree...\n");
		free_pops_index(file); // Dá free antes de abortar
		exit(0);
	}

	// Salva status e fecha o arquivo
	file->head.status = '1';
	store_pops_index_header(file);
	fclose(file->file);
}

/*
 * Função: save_pops_index_tree
 * Visão geral: Percorre a AVL In-Order recursivamente e salva registro a registro no disco
 * Entradas: (BLeaf*) da raiz da subárvore atual e (popsIndex*) com o índice completo
 * Saída: --
 * Escreve em disco: Índice inteiro
 * Posição do cursor no arquivo requerida antes do uso: -- (abre o arquivo)
 * Posição do cursor no arquivo após uso: -- (fecha o arquivo)
 */
bool save_pops_index_tree (const BLeaf* root, popsIndex* file) {
	// Se o nó recebido for nulo, já passou das folhas
	if (root == NULL)
		return true;

	// Percorrendo árvore In-Order
	// Desce pela esquerda
	if (!save_pops_index_tree(root->leftN, file))
		return false;

	// Escreve o registro campo a campo
	fwrite(&root->info.idPoPs,     sizeof(int),           1, file->file);
	fwrite(&root->info.byteOffset, sizeof(long long int), 1, file->file);

	// Desce pela direita
	if (!save_pops_index_tree(root->rightN, file))
		return false;
	
	return true; // Se nada falhou, tudo certo
}

/*
 * Função: free_pops_index
 * Visão geral: Fecha o índice na RAM
 * Entradas: (popsFile*) com os arquivos
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void free_pops_index (popsIndex* file) {
	freeAVL(file->index);
}

/*
 * Função: read_pops_index_header
 * Visão geral: Lê o cabeçalho do arquivo de índice
 * Entradas: (popsIndex*) do índice em questão
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do cabeçalho
 */
void read_pops_index_header (popsIndex* file) {
	fseek(file->file, 0, SEEK_SET);
	fread(&file->head.status,sizeof(char), 1, file->file);
}

/*
 * Função: store_pops_index_header
 * Visão geral: Grava o cabeçalho do arquivo de índice
 * Entradas: (popsIndex*) do índice em questão
 * Saída: --
 * Escreve em disco: 1 cabeçalho de índice
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: fim do cabeçalho
 */
void store_pops_index_header (popsIndex* file) {
	fseek(file->file, 0, SEEK_SET);
	fwrite(&file->head.status, sizeof(char), 1, file->file);
}

/*
 * Função: search_pops_index
 * Visão geral: Faz uma busca no índice
 * Entradas: (AVL) com o índice
 * Saída: offset do registro pedido. Retorna -1 se não encontrado
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
long long int search_pops_index (AVL tree, popsReg* reg) {
	data data_found = consultAVL(tree, reg->idPoPs);
	return data_found.byteOffset;
}

/*
 * Função: insert_pops_index
 * Visão geral: Faz uma inserção no índice
 * Entradas: (AVL) com o índice e o (popsReg*) do registro sendo inserido
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void insert_pops_index (AVL tree, popsReg* reg, long long int offset) {
	// Cria e adiciona o índice à AVL
	popsIndexReg neuIndex = {reg->idPoPs, offset};
	if (add2AVL(tree, &tree->root, neuIndex) == AVL_SUCCESS)
		tree->avlSize++;
	return;
}

/*
 * Função: remove_pops_index
 * Visão geral: Remove um registro do índice
 * Entradas: (AVL) com o índice e (int) com a chave de busca
 * Saída: offset do registro pedido. Retorna -1 se não encontrado
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void remove_pops_index (AVL tree, popsReg* reg) {
	if (removeAVLLeaf(&tree->root, reg->idPoPs) == AVL_SUCCESS)
		tree->avlSize--;
}
