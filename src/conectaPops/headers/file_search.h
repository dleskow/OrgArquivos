#include "file_structs.h"
#include "file_io.h"
#include <stdlib.h>

#ifndef FILE_SEARCH_HEADERS
#define FILE_SEARCH_HEADERS

// Define ação a ser realizada durante uma busca
typedef enum {
	DELETE = 1,
	PRINT = 2,
	UPDATE = 3,
} Action;

#endif

void conn_search_by_field (conectaPopsFile* file, conectaPopsReg* filter, conectaPopsReg* update, Action action); // Busca por campo e realiza uma ação
bool conn_filter_by_field (conectaPopsReg* reg, conectaPopsReg* filter);                                          // Verifica se o registro é filtrado (retorna bool)
void read_conn_fields (conectaPopsReg* reg);                                                                      // Lê um registro
void conn_search_by_RRN (conectaPopsFile* file, int rrn, Action action);                                          // Busca por RRN
