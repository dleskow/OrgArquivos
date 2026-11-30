#include "../../conectaPops/headers/file_structs.h"
#include "../../pops/headers/file_structs.h"
#include "../../pops/headers/file_io.h"
#include "file_structs.h"
#include "string.h"

analysisFields read_analysis_field();
void create_ordered_pops_file (popsFile* input_file       , char new_file_name[], analysisFields* order);
void create_ordered_conn_file (conectaPopsFile* input_file, char new_file_name[], analysisFields* order);
void order_by_fields(void** reg1, void** reg2, analysisFields* order);

bool compare_fields(void* reg1, void* reg2, analysisFields* order, fileType type);
void sort_by_fields (void** registers, int n_registers, analysisFields* order, fileType type);
void quick_sort (void** array, int begin, int end, analysisFields* order, fileType type);
int quick_sort_partition (void** array, int begin, int end, analysisFields* order, fileType type);
/*
void relate_pops();
void create_graph();
void count_cycles();
void get_max_speed();
void get_fastest_path();
*/
