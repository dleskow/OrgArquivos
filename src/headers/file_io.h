#include "file_structs.h"
#include <stdlib.h> // atoi
#include <string.h> // strsep, strcmp

typedef enum {
	DELETE = 1,
	PRINT = 2,
} Action;

void create_file (FILE* in, popsFile* file);
void store_header (popsFile* file);
void store_reg (popsFile* file, Reg* neu);
// bool remove (FILE* file, int rrn);
