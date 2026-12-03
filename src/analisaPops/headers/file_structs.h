#include <stdio.h>  // FILE struct
#include <stdbool.h>

#ifndef ANALYSIS_FILE_STRUCT_HEADERS
#define ANALYSIS_FILE_STRUCT_HEADERS

/*========== Enums: compreensão e modularização ==========*/

// Define o tipo do arquivo/registro e questão
typedef enum {
	CONN = 1,
	POPS = 2,
	GRAPH = 3,
} dataType;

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

/*========== TADs: Graph, Vertex, Aresta, List ==========*/

typedef struct Aresta Aresta;
struct Aresta {
	int idPoPsConectado;   // Id do PoPs conectado
	double velocidade;     // Velocidade (Gbi/s)
	double available_flow; // Para calcular o fluxo máximo --> guarda de informação quanto ainda pode passar por lá
	Aresta* pair;          // Link fácil para a aresta pareada --> ajuda na atualização do fluxo
	Aresta* prev;          // Encadeamento da lista: anterior --> Não realmente utilizado... TODO: remover
	Aresta* next;          // Encadeamento da lista: próximo
};

typedef Aresta* List;

typedef struct Vertex Vertex;
struct Vertex {
	List connections;                   // Lista dos PoPs adjascentes
	int idPoPs;                          // idPoPs
	char siglaPais[3];                   // Sigla do país --> Byte extra para \0
	char nomePoPs[MAX_CAMPOS_VARIAVEIS]; // Nome do PoPs
	char nomePais[MAX_CAMPOS_VARIAVEIS]; // Nome do país
};

typedef struct {
	Vertex** vertex; // Array de vértices
	int n_vertex;    // Número de vértices -> permite busca binária
} Graph;

#endif
