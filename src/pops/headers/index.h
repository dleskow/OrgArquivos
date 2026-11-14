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

long long int search_pops_index (popsFile* file, int idPoPs);                  // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)

void insert_pops_index (popsFile* file);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)
void remove_pops_index (popsFile* file);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)
void update_pops_index (popsFile* file);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)

void store_pops_index_header (popsFile* file);                        // Escreve header do índice no disco
void store_pops_index (popsFile* file);                               // Escreve índice no disco

#endif
