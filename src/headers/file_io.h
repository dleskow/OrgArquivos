#include "file_structs.h"
#include <stdlib.h>
#include <string.h>

void create_file (FILE* in, popsFile* file);         // Cria .bin a partir de .csv
void open_file (popsFile* file, char mode[]);        // Abre o arquivo, verifica existência e integridade

void read_header (popsFile* file);                   // Lê o cabeçalho do arquivo e guarda na RAM (struct.header)
void store_header (popsFile* file);                  // Passa o cabeçalho da RAM para o disco
void print_header (popsFile* file);                  // Função de Debug: printa o cabeçalho

void update_reg (popsFile* file, Reg* reg, int rrn); // Atualiza registro
void store_reg (popsFile* file, Reg* neu);           // Escreve registro no disco
void remove_reg (popsFile* file, int rrn);           // Remove registro e atualiza a pilha
void read_reg (Reg* reg);                            // Lê registro (lida com NULO)
void print_reg (Reg* reg);                           // Printa registro (lida com NULO)
