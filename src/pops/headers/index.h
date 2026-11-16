#include "avl_structure.h"
#include "file_structs.h"
#include "file_search.h"
#include <stdlib.h>
#include <string.h>

void open_pops_index_file (popsIndex* file, char mode[]);              // Abre o arquivo de índice no modo de operação pedido

// Mexem no disco
void create_pops_index (popsFile* file);                               // Cria o índice na RAM a partir do arquivo de registros .bin
void load_pops_index (popsFile* file);                                 // Cria o índice na RAM a partir do arquivo de índice
void save_pops_index (popsIndex* file);                                // Salva o índice da RAM no disco
bool save_pops_index_tree (const BLeaf* root, popsIndex* file);        // Percorre a AVL In-Order recursivamente e salva registro a registro no disco

void free_pops_index (popsIndex* file);                                // Fecha o índice na RAM

// Cabeçalho
void read_pops_index_header (popsIndex* file);                         // Lê o cabeçalho do arquivo de índice
void store_pops_index_header (popsIndex* file);                        // Grava o cabeçalho do arquivo de índice

// Interações pontuais com o índice
long long int search_pops_index (AVL tree, popsReg* reg);              // Faz uma busca no índice
void insert_pops_index (AVL tree, popsReg* reg, long long int offset); // Faz uma inserção no índice
void remove_pops_index (AVL tree, popsReg* reg);                       // Remove um registro do índice
