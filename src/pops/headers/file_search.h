#ifndef POPS_FILE_SEARCH_HEADERS
#define POPS_FILE_SEARCH_HEADERS

#include <stdlib.h>

#include "../../fornecidas.h"
#include "file_io.h"
#include "file_structs.h"

// Define ação a ser realizada durante uma busca
#ifndef ACTION_DEFINED
#define ACTION_DEFINED

typedef enum {
    DELETE = 1,
    PRINT = 2,
    UPDATE = 3,
} Action;

#endif // ACTION_DEFINED

typedef enum {
	FOR_INDEX = 1,
	COMPLETE = 2,
} Read_Mode;

void pops_search_by_field (popsFile* file, popsReg* filter, popsReg* update, Action action); // Busca por campo e realiza uma ação
bool pops_filter_by_field (popsReg* reg, popsReg* filter);                                          // Verifica se o registro é filtrado (retorna bool)
void pops_action_on_reg (popsFile* file, popsReg* current, popsReg* update, Action action, long long int offset);
bool pops_reg_from_disk (popsFile* file, popsReg* read, Read_Mode mode);
void read_pops_fields (popsReg* reg); // Lê um registro

#endif // POPS_FILE_SEARCH_HEADERS
