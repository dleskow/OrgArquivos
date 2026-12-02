#include "../../conectaPops/headers/file_io.h"
#include "../../pops/headers/file_io.h"
#include "file_structs.h"
#include "string.h"

/*========== TADs: Graph, Vertex, Aresta, List ==========*/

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

/*========== Graph functions ==========*/

void merge_files (popsFile* pops_file, analysisFields pops_field, conectaPopsFile* conn_file, analysisFields conn_field, Graph* graph, mergeMode mode); // Percorre ambos os arquivos no modo selecionado, realizando sua junção
Graph create_graph (popsFile* pops_file, analysisFields pops_field, conectaPopsFile* conn_file, analysisFields conn_field); // Cria grafo a partir dos arquivos
void graph_add_vertex (Graph* graph, popsReg* reg);            // Adiciona vértice ao grafo
void graph_add_connection (Graph* graph, conectaPopsReg* reg); // Adiciona aresta bidirecional ao grafo
void print_graph (Graph* graph);                               // Printa o grafo no formato vértice e sua lista de arestas
void destroy_graph (Graph* graph);                             // Libera o grafo da RAM

// Algorithms
int count_cycles (Graph* graph);                               // 
int get_max_flow (Graph* graph, int idOrigin, int idDestiny);  // 
int get_min_path_with_stop (Graph* graph, int idOrigin, int idDestiny, int idStop); // 
int get_min_path (Graph* graph, int idOrigin, int idDestiny);  // 

void print_vertex (Vertex* v); // Printa as informações do vértice
void print_aresta (Aresta* a); // Printa as informações da aresta
// void graph_search_element (List node, int idPoPsConectado, double velocidade);

/*========== List functions ==========*/

// Implementa lista:
//  - Duplamente encadeada
//  - Inserção ordenada (por idPoPsConectado, crescente)
// //  - Remoção arbitrária
void list_add_element (List* head, int idPoPsConectado, double velocidade); // Adiciona aresta à lista
void list_destroy (List* head);                                             // Libera a lista da RAM
// void list_remove_element (List node, int idPoPsConectado);
// void list_search_element (List node, int idPoPsConectado);
