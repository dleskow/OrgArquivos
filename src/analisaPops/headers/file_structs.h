#include <stdio.h>  // FILE struct
#include <stdbool.h>

#ifndef ANALYSIS_FILE_STRUCT_HEADERS
#define ANALYSIS_FILE_STRUCT_HEADERS

// Define o tipo do arquivo/registro e questão
typedef enum {
	CONN = 1,
	POPS = 2,
} fileType;

// Define a ação ao percorrer os dois arquivos
typedef enum {
	MERGE_PRINT = 1,
	MERGE_GRAPH = 2,
} mergeMode;

// Define os campos possíveis de serem selecionados
#define MAX_ANALYSIS_FIELDS 8 // Máximo real é 4, mas ninguém se importa
typedef enum {
	NONE =              0,
	ID_POPS =           1,
	ID_POPS_CONECTADO = 2,
	VELOCIDADE =        3,
	UNIDADE_MEDIDA =    4,
	SIGLA_PAIS =        5,
	NOME_POPS =         6,
	NOME_PAIS =         7,
} analysisFields;

#endif
