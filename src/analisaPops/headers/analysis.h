#include "../../conectaPops/headers/file_structs.h"
#include "../../conectaPops/headers/file_io.h"
#include "../../pops/headers/file_structs.h"
#include "../../pops/headers/file_io.h"
#include "file_structs.h"
#include "string.h"

analysisFields read_analysis_field(); // Lê o campo selecionado pelo stdin

// Utilizam os arquivos de fato
void merge_files (popsFile* pops_file, analysisFields pops_fiels, conectaPopsFile* conn_file, analysisFields conn_fiels); // Printa a junção dos arquivos
void create_ordered_pops_file (popsFile* file       , char new_file_name[], analysisFields* order); // Cria arquivo Pops ordenado a partir de arquivo Pops normal
void create_ordered_conn_file (conectaPopsFile* file, char new_file_name[], analysisFields* order); // Cria arquivo conectaPops ordenado a partir de arquivo conectaPops normal

// Funções de comparação e ordenação (RAM)
bool compare_fields (void* reg1, void* reg2, fileType type, analysisFields* order);                // Compara dois registros de forma semelhante a "<", mas considerando todos os campos fornecidos
void sort_by_fields (void** registers, int n_registers, analysisFields* order, fileType type);     // Ordena um arquivo na RAM utilizando o método de ordenação escolhido e a ordem fornecida
void quick_sort (void** array, int begin, int end, analysisFields* order, fileType type);          // Ordena um array de ponteiros na RAM utilizando o Quick Sort
int quick_sort_partition (void** array, int begin, int end, analysisFields* order, fileType type); // Particiona o array utlizando o pivô escolhido (meio) e segundo a função de ordenação compare_fields()

/*
void relate_pops();
void create_graph();
void count_cycles();
void get_max_speed();
void get_fastest_path();
*/
