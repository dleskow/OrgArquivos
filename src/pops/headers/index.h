#ifndef POPS_INDEX_HEADERS
#define POPS_INDEX_HEADERS

#include "avl_structure.h"
#include "file_structs.h"

// FUNÇÕES INTERNAS
bool load_pops_index_tree (popsFile* file, AVL tree);
bool store_pops_index_tree (const BLeaf* root, indexFile* index_file);

// FUNÇÕES PÚBLICAS
void open_pops_index_file (popsFile* file, char mode[]);                   // Abre o arquivo, verifica existência e integridade
void create_pops_index_file (popsFile* pops_file, indexFile* index_file);                    // Cria .bin a partir de .csv

AVL load_index_tree (indexFile* index_file);

long long int search_pops_index (AVL tree, int idPoPs);

void insert_pops_index (AVL tree, int idPoPs, long long int offset);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)
void remove_pops_index (AVL tree, int idPoPs);                        // Remove o índice da árvore a partir do idPoPs
void update_pops_index (popsFile* file);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)

void store_pops_index (popsFile* file, AVL tree);

#endif
