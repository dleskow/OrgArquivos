#ifndef CONN_FILE_IO_HEADERS
#define CONN_FILE_IO_HEADERS

#include <stdlib.h>
#include <string.h>

#include "file_structs.h"

void create_conn_file (FILE* in, conectaPopsFile* file);                    // Cria .bin a partir de .csv
void open_conn_file (conectaPopsFile* file, char mode[]);                   // Abre o arquivo, verifica existência e integridade

void read_conn_header (conectaPopsFile* file);                              // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)
void store_conn_header (conectaPopsFile* file);                             // Passa o cabeçalho da RAM para o disco
void print_conn_header (conectaPopsFile* file);                             // Função de Debug: printa o cabeçalho

void update_conn_reg (conectaPopsFile* file, conectaPopsReg* reg, int rrn); // Atualiza registro
void store_conn_reg (conectaPopsFile* file, conectaPopsReg* neu);           // Escreve registro no disco
void remove_conn_reg (conectaPopsFile* file, int rrn);                      // Remove registro e atualiza a pilha
void read_conn_reg (conectaPopsReg* reg);                                   // Lê registro (lida com NULO)
void print_conn_reg (conectaPopsReg* reg);                                  // Printa registro (lida com NULO)

#endif
