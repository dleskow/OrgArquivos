#include "file_structs.h"
#include <stdlib.h> // atoi
#include <string.h> // strsep, strcmp

void create_file (FILE* in, popsFile* file);
void open_file (popsFile* file, char mode[]);
void read_header (popsFile* file);
void store_header (popsFile* file);
void write_reg (popsFile* file, Reg* reg);
void update_reg (popsFile* file, Reg* reg, int rrn);
void store_reg (popsFile* file, Reg* neu);
void remove_reg (popsFile* file, int rrn);
void read_reg (Reg* reg);
void print_reg (Reg* reg);
void print_header (popsFile* file);
