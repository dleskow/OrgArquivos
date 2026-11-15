#include "avl_structure.h"
#include "file_structs.h"
#include "file_search.h"
#include <stdlib.h>
#include <string.h>

// TODO: ajeitar comentários
void open_pops_index_file (popsIndex* file, char mode[]);                   // Abre o arquivo, verifica existência e integridade

// Mexem no disco
void create_pops_index (popsFile* file);
void load_pops_index (popsFile* file);
void save_pops_index (popsIndex* file);                               // Escreve índice no disco
bool save_pops_index_tree (const BLeaf* root, popsIndex* file);
void close_pops_index (popsIndex* file);

void read_pops_index_header (popsIndex* file);
void store_pops_index_header (popsIndex* file);
void close_pops_index (popsIndex* file);

long long int search_pops_index (AVL tree, popsReg* reg);

void insert_pops_index (AVL tree, popsReg* reg, long long int offset);
void remove_pops_index (AVL tree, popsReg* reg);
