#ifndef CONN_FILE_SEARCH_HEADERS
#define CONN_FILE_SEARCH_HEADERS

#include <stdlib.h>

#include "file_io.h"
#include "file_structs.h"

#ifndef ACTION_DEFINED
#define ACTION_DEFINED

typedef enum { // Define ação a ser realizada durante uma busca
    DELETE = 1,
    PRINT = 2,
    UPDATE = 3,
    INSERTION = 4,
} Action;

#endif // ACTION_DEFINED

void conn_search_by_field (conectaPopsFile* file, conectaPopsReg* filter, conectaPopsReg* update, Action action); // Busca por campo e realiza uma ação
bool conn_filter_by_field (conectaPopsReg* reg, conectaPopsReg* filter);                                          // Verifica se o registro é filtrado (retorna bool)
void read_conn_fields (conectaPopsReg* reg);                                                                      // Lê um registro
void conn_search_by_RRN (conectaPopsFile* file, int rrn, Action action);                                          // Busca por RRN

#endif // CONN_FILE_SEARCH_HEADERS
