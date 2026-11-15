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

#ifndef POPS_REG_READ_MODE
#define POPS_REG_READ_MODE

typedef enum {
	INDEX    = 1,
	COMPLETE = 2,
} readMode;

#endif


void pops_search_by_field (popsFile* file, popsReg* filter, popsReg* update, Action action); // Busca por campo e realiza uma ação
bool pops_filter_by_field (popsReg* reg, popsReg* filter);                                          // Verifica se o registro é filtrado (retorna bool)
void pops_action_on_reg (popsFile* file, popsReg* current, popsReg* update, Action action, long long int offset);
bool pops_reg_from_disk (popsFile* file, popsReg* read, readMode mode);
void read_pops_fields (popsReg* reg);                                                                      // Lê um registro
