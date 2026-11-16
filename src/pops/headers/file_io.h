#include "../../fornecidas.h"
#include "file_structs.h"
#include <stdlib.h>
#include <string.h>

#ifndef POPS_REG_READ_MODE
#define POPS_REG_READ_MODE

// Tipo de leitura do registro do disco
typedef enum {
	INDEX    = 1, // Precisa ler menos campos
	COMPLETE = 2,
} readMode;

#endif

// Usado para sobrescrever campos com lixo em remove_pops_reg
#define GARBAGE_LEN (sizeof(int) + 2*sizeof(char) + 2*MAX_CAMPOS_VARIAVEIS*sizeof(char))

void create_pops_file (FILE* in, popsFile* file);                       // Cria arquivo pops .bin a partir de entrada .csv no formato especificado
															            // e ordem das colunas fixa
void open_pops_file (popsFile* file, char mode[]);                      // Abre o arquivo e puxa o cabeçalho, quando cabível.
															            // Se for alterar o arquivo, também atualiza o status

void read_pops_header (popsFile* file);                                 // Lê cabeçalho do disco para a RAM
void store_pops_header (popsFile* file);                                // Escreve cabeçalho no disco
void print_pops_header (popsFile* file);                                // (Apenas para debug) Printa header do cabeçalho do (popsFile)

void insert_pops_reg (popsFile* file, popsReg* neu);                    //  Grava um novo registro no disco -> acha a posição e chama pops_reg_to_disk().
															            //  Além disso, atualiza o índice de acordo.
void pops_reg_to_disk (popsFile* file, popsReg* neu);                   // Escreve registro para o disco
bool pops_reg_from_disk (popsFile* file, popsReg* read, readMode mode); // Lê registro do disco para a RAM
void update_pops_reg (popsReg* reg, popsReg* update);                   // Atualiza um registro (RAM)
void remove_pops_reg (popsFile* file, long long int offset);            // Remove registro e atualiza a lista
void read_pops_reg (popsReg* reg);                                      // Lê registro de stdin (lida com NULO)
void print_pops_reg (popsReg* reg);                                     // Printa registro em stdout (lida com NULO)

// Apenas declaração, mas pertence ao index.h --> tentaiva de include dele não é legal...
void insert_pops_index (AVL tree, popsReg* reg, long long int offset);
