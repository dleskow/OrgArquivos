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


void search_by_field (popsFile* file, Reg* filter, Reg* update, Action action); // Busca por campo e realiza uma ação
bool filter_by_field (Reg* reg, Reg* filter);                                   // Verifica se o registro é filtrado (retorna bool)
void read_fields (Reg* reg);                                                    // Lê um registro
void search_by_RRN (popsFile* file, int rrn, Action action);                    // Busca por RRN

#endif
