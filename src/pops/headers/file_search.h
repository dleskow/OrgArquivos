#include "../../fornecidas.h"
#include "file_structs.h"
#include "file_io.h"
#include <stdlib.h>

#ifndef FILE_SEARCH_HEADERS
#define FILE_SEARCH_HEADERS

// Define ação a ser realizada durante uma busca
typedef enum {
	DELETE = 1,
	PRINT  = 2,
	UPDATE = 3,
} Action;

#endif

void pops_search_by_field (popsFile* file, popsReg* filter, popsReg* update, Action action);          // Busca registros a partir de um filtro
bool pops_filter_by_field (popsReg* reg, popsReg* filter);                                            // Verifica se o registro está de acordo com um filtro
void pops_action_on_reg (popsFile* file, popsReg* current, popsReg* update, Action action, long long int offset); // Faz uma ação sobre o registro buscado
void read_pops_fields (popsReg* reg);                                                                 // Lê filtros passados pelo stdin para um (popsReg) de filtro
