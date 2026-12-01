#include "file_structs.h"
#include <stdlib.h>
#include <string.h>

void create_conn_file (FILE* in, conectaPopsFile* file);                    // Cria arquivo conectaPops .bin a partir de entrada .csv no formato
																			// especificado e ordem das colunas fixa
void open_conn_file (conectaPopsFile* file, char mode[]);                   // Abre o arquivo e puxa o header, quando cabível.
																			// Se for alterar o arquivo, também atualiza o status

void read_conn_header (conectaPopsFile* file);                              // Lê header do disco para a RAM
void store_conn_header (conectaPopsFile* file);                             // Escreve header no disco
void print_conn_header (conectaPopsFile* file);                             // (Apenas para debug) Printa header do (conectaPopsFile)

void conn_reg_to_disk (conectaPopsFile* file, conectaPopsReg* neu);         // Escreve registro para o disco
bool conn_reg_from_disk (conectaPopsFile* file, conectaPopsReg* read);      // Lê registro do disco para a RAM
void update_conn_reg (conectaPopsFile* file, conectaPopsReg* reg);          // Atualiza registro no disco de acordo com as atualizações
void insert_conn_reg (conectaPopsFile* file, conectaPopsReg* neu);          // Grava um novo registro no disco -> pega a posição na pilha e chama conn_reg_to_disk()
void remove_conn_reg (conectaPopsFile* file, int rrn);                      // Remove um registro e acrescenta seu espaço à pilha de removidos
void read_conn_reg (conectaPopsReg* reg);                                   // Lê registro de stdin (lida com NULO)
void print_conn_reg (conectaPopsReg* reg);                                  // Printa registro em stdout (lida com NULO)
