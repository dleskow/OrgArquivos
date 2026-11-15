#ifndef POPS_FILE_IO_HEADERS
#define POPS_FILE_IO_HEADERS

#include "../../fornecidas.h"
#include "file_structs.h"

// Usado para sobrescrever campos com lixo em remove_pops_reg
#define GARBAGE_LEN (sizeof(int) + 2*sizeof(char) + 2*MAX_CAMPOS_VARIAVEIS*sizeof(char))

void create_pops_file (FILE* in, popsFile* file);                    // Cria .bin a partir de .csv
void open_pops_file (popsFile* file, char mode[]);                   // Abre o arquivo, verifica existência e integridade

void open_index_file (indexFile* file, char mode[]);                    // Abre o arquivo de index, verifica existência e integridade

void read_pops_header (popsFile* file);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.popsHeader)
void store_pops_header (popsFile* file);                             // Passa o cabeçalho da RAM para o disco
void print_pops_header (popsFile* file);                             // Função de Debug: printa o cabeçalho

void read_index_header (indexFile* file);                              // Lê o cabeçalho do arquivo de index e guarda na RAM (struct.indexHeader)
void store_index_header (indexFile* file);                             // Passa o cabeçalho da RAM para o disco

void read_index_header (indexFile* file);                              // Lê o cabeçalho do arquivo de index e guarda na RAM (struct.indexHeader)
void store_index_header (indexFile* file);                             // Passa o cabeçalho da RAM para o disco

void pops_insertions (popsFile* file, int insertions); // Faz a quantidade de inserções requeridas no popsFile

long long int insert_pops_reg (popsFile* file, popsReg* neu);           // Escreve registro no disco
void pops_reg_to_disk (popsFile* file, popsReg* neu);
void update_pops_reg (popsReg* reg, popsReg* update);
void remove_pops_reg (popsFile* file, long long int offset);                      // Remove registro e atualiza a pilha
void read_pops_reg (popsReg* reg);                                   // Lê registro (lida com NULO)
void print_pops_reg (popsReg* reg);                                  // Printa registro (lida com NULO)

#endif
