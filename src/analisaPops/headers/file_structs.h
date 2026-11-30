#include <stdio.h>  // FILE struct
#include <stdbool.h>

#ifndef ANALYSIS_FILE_STRUCT_HEADERS
#define ANALYSIS_FILE_STRUCT_HEADERS

/*==========  ==========*/

typedef enum {
	CONN = 1,
	POPS = 2,
} fileType;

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
