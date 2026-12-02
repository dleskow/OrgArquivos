#include "../../conectaPops/headers/file_io.h"
#include "../../pops/headers/file_io.h"
#include "file_structs.h"
#include "string.h"

typedef struct Aresta Aresta;
struct Aresta {
	int idPoPsConectado; // Id do PoPs conectado
	double velocidade;   // Velocidade (Gbi/s)
	Aresta* prev;        // Encadeamento da lista: anterior
	Aresta* next;        // Encadeamento da lista: próximo
};

typedef Aresta* List;

typedef struct {
	List connections;                   // Lista dos PoPs adjascentes
	int idPoPs;                          // idPoPs
	char siglaPais[3];                   // Sigla do país --> Byte extra para \0
	char nomePoPs[MAX_CAMPOS_VARIAVEIS]; // Nome do PoPs
	char nomePais[MAX_CAMPOS_VARIAVEIS]; // Nome do país
} Vertex;

// Assume que os idPoPs são praticamente sequenciais (densos)
typedef struct {
	Vertex* vertex; // Array de vértices
	int n_vertex;   // Número de vértices -> permite busca binária
} Graph;

Graph create_graph (popsFile* pops_file, analysisFields pops_fiels, conectaPopsFile* conn_file, analysisFields conn_fiels); // 
void graph_add_vertex (Graph* graph, popsReg* reg);
void graph_add_connection (Graph* graph, int id, conectaPopsReg* reg);
void print_graph (Graph* graph);
void destroy_graph (Graph* graph);

void print_vertex (Vertex* v);
void print_aresta (Aresta* a);
// void graph_search_element (List node, int idPoPsConectado, double velocidade);

// Implementa lista:
//  - Duplamente encadeada
//  - Inserção ordenada (por idPoPsConectado, crescente)
//  - Remoção arbitrária
void list_add_element (List* head, int idPoPsConectado, double velocidade);
void list_destroy (List* head);
// void list_remove_element (List node, int idPoPsConectado);
// void list_search_element (List node, int idPoPsConectado);
