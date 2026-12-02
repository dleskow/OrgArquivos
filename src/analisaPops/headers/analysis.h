#include "../../conectaPops/headers/file_io.h"
#include "../../pops/headers/file_io.h"
#include "file_structs.h"
#include "string.h"

analysisFields read_analysis_field(); // Lê o campo selecionado pelo stdin

// Utilizam os arquivos de fato
void merge_files (popsFile* pops_file, analysisFields pops_field, conectaPopsFile* conn_file, analysisFields conn_field); // Percorre ambos os arquivos e printa sua junção
void create_ordered_pops_file (popsFile* file       , char new_file_name[], analysisFields* order); // Cria arquivo Pops ordenado a partir de arquivo Pops normal
void create_ordered_conn_file (conectaPopsFile* file, char new_file_name[], analysisFields* order); // Cria arquivo conectaPops ordenado a partir de arquivo conectaPops normal

// Funções de comparação e ordenação (RAM)
bool compare_fields (void* reg1, void* reg2, dataType type, analysisFields* order);                // Compara dois registros de forma semelhante a "<", mas considerando todos os campos fornecidos
void sort_by_fields (void** registers, int n_registers, analysisFields* order, dataType type);     // Ordena um arquivo na RAM utilizando o método de ordenação escolhido e a ordem fornecida
void quick_sort (void** array, int begin, int end, analysisFields* order, dataType type);          // Ordena um array de ponteiros na RAM utilizando o Quick Sort
int quick_sort_partition (void** array, int begin, int end, analysisFields* order, dataType type); // Particiona o array utlizando o pivô escolhido (meio) e segundo a função de ordenação compare_fields()
