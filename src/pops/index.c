#include "headers/index.h"
#include "headers/file_io.h"
#include "headers/file_search.h"
#include "headers/avl_structure.h"

/* FUNÇÕES INTERNAS */

/*
 * Função: create_pops_index
 * Visão geral: Lê o arquivo pops registro a registro (pegando só as informações necessárias) e monta a AVL de índices na RAM
 * Entrada1: (popsFile*) do arquivo pops (fonte)
 * Entrada2: (AVL) árvore de índices vazia (destino)
 * Saída: true em caso de sucesso; false em caso de falha
 * Não escreve em disco
 * Posição do cursor no arquivo de pops após uso: fim do arquivo
 */
bool load_pops_index_tree (popsFile* file, AVL tree) {
    long long int offset = POPS_HEADER_SIZE;

    if (file->head.proxByteOffset < offset) // Checagem inicial para ver se o arquivo pops tem dados
        return false;

    while (offset < file->head.proxByteOffset) { // Loop para percorrer o arquivo pops até chegar na posição de nova inserção
        if (fseek(file->file, offset, SEEK_SET) != 0)
            return false;

        popsReg current = {0};
        bool not_removed = pops_reg_from_disk(file, &current, FOR_INDEX);

        if (feof(file->file))
            return false;

		// Caso o registro naõ esteja removido, é adicionado na AVL
        if (not_removed) {
            indexReg entry = {current.idPoPs, offset};
            if (add2AVL(tree, &tree->root, entry) != SUCCESS) // Checa se a inserção funcionou
                return false;
            tree->avlSize++;
        }

		// Incrementa o byteoffset
        offset += current.tamanhoRegistro;
    }

	bool isEverythingFine = (fseek(file->file, 0, SEEK_END) == 0); // Coloca o ponteiro no fim do arquivo e checa se deu certo
    
	return isEverythingFine;
}

/*
 * Função: store_pops_index_tree
 * Visão geral: Grava os pares idPoPs/byteoffset em ordem crescente de idPoPs no arquivo index_file lendo a AVL in order.
 * Entrada1: (BLeaf*) nó raíz da árvore de índices (fonte)
 * Entrada2: (indexFile*) do arquivo de índices vazio posicionado após o cabeçalho (destino)
 * Saída: true em caso de sucesso; false em caso de falha de escrita.
 * Posição do cursor no arquivo de índice após sucesso: após o último índice gravado.
 */
bool store_pops_index_tree (const BLeaf* root, indexFile* index_file) {
    if (root == NULL) // Se o nó recebido for nulo, passou da folha e não há nada mais a inserir aqui e retorna true
        return true;

    // Percorrendo árvore "In Order"
    if (!store_pops_index_tree(root->leftN, index_file)) // Desce primeiro à esquerda
        return false;

    if (fwrite(&root->info.idPoPs, sizeof(int), 1, index_file->file) != 1) // Escreve o idPoPs e checa se deu certo
        return false;

    if (fwrite(&root->info.byteoffset, sizeof(long long int), 1, index_file->file) != 1) // Escreve o offset e checa se deu certo
        return false;

	if (!store_pops_index_tree(root->rightN, index_file)) // Desce à direita por fim
		return false;
	
	return true; // Se chegar aqui, deu tudo certo
}

/*
 * Função: abort_avl_creation
 * Visão geral: Liberar espaço da AVL e encerrar o programa corretamente caso algum erro ocorra no processo de criação do arquivo de índice
 */
void abort_avl_creation(AVL tree) {
	freeAVL(tree);
    printf("Falha no processamento do arquivo.\n");
    exit(0);
}

// Abre o arquivo de index e acessa o cabeçalho, quando possivel
void open_index_file (indexFile* file, char mode[]) {
	// Abre arquivo de index
	file->file = fopen(file->name, mode);
	if (!file->file) {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
	// Se você vai só escrever ele (acessando pela primeira vez), então não precisa ler o header
	if (strstr(mode, "w"))
		return;

	// Se vai ler, é preciso consultar o status
	read_index_header(file);
	if (file->head.status != '1') {
		printf("Falha no processamento do arquivo.\n");
		exit(0);
	}
}

/*
 * Função: create_pops_index
 * Visão geral: Cria índice do arquivo pops
 * Entrada1: (popsFile*) do arquivo pops (fonte)
 * Entrada2: (indexFile*) do arquivo de índice (destino)
 * Saída: (void)
 * Escreve em disco: Escreve o header do arquivo pops, o header do arquivo de índice e os N pares índices/byte offset
 * Posição do cursor no arquivo após uso: fim do arquivo de pops e após o último dado gravado no arquivo de índice
 */
void create_pops_index_file (popsFile* pops_file, indexFile* index_file) {
    AVL tree = createAVL();

    // Inicializa e grava o cabeçalho do arquivo de índice com status inconsistente
    index_file->head = (indexHeader){'0'};
    store_index_header(index_file);

	if (tree == NULL || ferror(index_file->file)) // Faz verificações de segurança e aborta caso necessário
        abort_avl_creation(tree);

    if (!load_pops_index_tree(pops_file, tree)) // Carrega a árvore de índices e aborta se der errado
        abort_avl_creation(tree);

    if (!store_pops_index_tree(tree->root, index_file)) // Grava a árvore de índices no arquivo de índice e aborda se der errado
		abort_avl_creation(tree);

    // Só atualiza a consistência após gravar tudo;
    index_file->head.status = '1';
    store_index_header(index_file);

	fseek(index_file->file, 0, SEEK_END); // Deixa o ponteiro no fim do arquivo de índices
      
    pops_file->index = *index_file; // Amexa p arquivo de índice ao arquivo pops

    freeAVL(tree); // Limpa o espaço da árvore

    return;
}

/*
 * Carrega uma AVL a partir de um arquivo de índices já aberto
 * Entrada: indexFile aberto em modo de leitura.
 * Saída: AVL pronta, inclusive vazia; NULL em caso de falha
 * O chamador é responsável por liberar a árvore com freeAVL
 * Posição do cursor após sucesso: fim do arquivo de índices
 */
AVL load_index_tree (indexFile* index_file) {
    if (index_file->file == NULL)
        return NULL;

    // Confere o status no disco para não aceitar um arquivo sem cabeçalho.
    fseek(index_file->file, 0, SEEK_SET);
    if (fread(&index_file->head.status, sizeof(char), 1, index_file->file) != 1 || index_file->head.status != '1')
        return NULL;

    AVL tree = createAVL();
    if (tree == NULL) // Verifica se a criação da árvore funcionou
        return NULL;

    while (true) {
        indexReg entry;

        int bytes_read = fread(&entry.idPoPs, 1, sizeof(int), index_file->file);
        bytes_read += fread(&entry.byteoffset, 1, sizeof(long long int), index_file->file); // Guarda a quantidade de bytes lido para verificar
        if (feof(index_file->file) || bytes_read != 12) // Se a leitura for inválida ou chegar no fim do arquivo, encerra o loop
            break;

        if (add2AVL(tree, &tree->root, entry) != SUCCESS)
            abort_avl_creation(tree);

        // Soma o valor da AVL
        tree->avlSize++;
    }
    return tree;
}

// Busca na ávore o byteoffset do idPoPs requerido, retorna -1 se não achar
long long int search_pops_index (AVL tree, int idPoPs) {
    data data_found = consultAVL(tree, idPoPs);
    return data_found.byteoffset;
}

void insert_pops_index (AVL tree, int idPoPs, long long int offset) {
    indexReg neuIndex = {idPoPs, offset};

    if (add2AVL(tree, &tree->root, neuIndex) == SUCCESS) // Adiciona o índice à AVL
        tree->avlSize++;
    
    return;
}

// Remove o índice do respectivo idPoPs da AVL.
void remove_pops_index (AVL tree, int idPoPs) {
    if (removeAVLLeaf(&tree->root, idPoPs) == SUCCESS) {
        tree->avlSize--;
    }
    return;
}

void update_pops_index (popsFile* file) {
	return;
}

/*
 * Função: grava novamento o arquivo de índices após as remoções
 * Abre o arquivo limpando a versão anterior
 * O arquivo permanece aberto para ser fechado na main
 * Deixa o ponteiro do arquivo de índice no final
 */
void store_pops_index (popsFile* file, AVL tree) {
    fclose(file->index.file);
    open_index_file(&file->index, "wb");

    file->index.head.status = '0';
    store_index_header(&file->index);

    if (!store_pops_index_tree(tree->root, &file->index)) // Na prática essa função é só uma interface que faz a impressão de corretude no header
        abort_avl_creation(tree);

    file->index.head.status = '1';
    store_index_header(&file->index);
    fseek(file->index.file, 0, SEEK_END);
}

