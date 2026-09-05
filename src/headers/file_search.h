#include "file_structs.h"
#include "file_io.h"
#include <stdlib.h> // exit

#ifndef FILE_SEARCH_HEADERS
#define FILE_SEARCH_HEADERS

typedef enum {
	DELETE = 1,
	PRINT = 2,
	UPDATE = 3,
} Action;


void search_by_field (popsFile* file, Reg* filter, Reg* update, Action action);
bool filter_by_field (Reg* reg, Reg* filter);
void read_fields (Reg* reg);
void search_by_RRN (popsFile* file, int rrn, Action action);

#endif
