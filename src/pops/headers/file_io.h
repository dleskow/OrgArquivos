#include "../../fornecidas.h"
#include "file_structs.h"
#include <stdlib.h>
#include <string.h>

// Usado para sobrescrever campos com lixo em remove_pops_reg
#define GARBAGE_LEN (sizeof(int) + 2*sizeof(char) + 2*MAX_CAMPOS_VARIAVEIS*sizeof(char))

void create_pops_file (FILE* in, popsFile* file);                    // Cria .bin a partir de .csv
void open_pops_file (popsFile* file, char mode[]);                   // Abre o arquivo, verifica existência e integridade

void read_pops_header (popsFile* file);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)
void store_pops_header (popsFile* file);                             // Passa o cabeçalho da RAM para o disco
void print_pops_header (popsFile* file);                             // Função de Debug: printa o cabeçalho

void insert_pops_reg (popsFile* file, popsReg* neu);           // Escreve registro no disco
void pops_reg_to_disk (popsFile* file, popsReg* neu);
void update_pops_reg (popsReg* reg, popsReg* update);
void remove_pops_reg (popsFile* file, long long int offset);                      // Remove registro e atualiza a pilha
void read_pops_reg (popsReg* reg);                                   // Lê registro (lida com NULO)
void print_pops_reg (popsReg* reg);                                  // Printa registro (lida com NULO)

// Apenas declaração, mas pertence ao index.h --> tentaiva de include dele não é legal...
void insert_pops_index (AVL tree, popsReg* reg, long long int offset);
