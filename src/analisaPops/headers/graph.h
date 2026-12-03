#include "../../conectaPops/headers/file_io.h"
#include "../../pops/headers/file_io.h"
#include "file_structs.h"
#include "analysis.h"
#include "string.h"

/*========== Graph functions ==========*/

Graph create_graph (popsFile* pops_file, analysisFields pops_field, conectaPopsFile* conn_file, analysisFields conn_field); // Cria grafo a partir dos arquivos
void graph_add_vertex (Graph* graph, popsReg* reg);            // Adiciona vértice ao grafo
int graph_get_vertex (Graph* graph, int id);                   // Pega o vértice do grafo com determinado idPoPs
void graph_add_connection (Graph* graph, conectaPopsReg* reg); // Adiciona aresta bidirecional ao grafo, quando cabível
void print_graph (Graph* graph);                               // Printa o grafo no formato vértice e sua lista de arestas
void destroy_graph (Graph* graph);                             // Libera o grafo da RAM

// Algorithms
int count_cycles (Graph* graph);                                 // Conta ciclos simples no grafo não orientado
int find_cycles (Graph* graph, int origin, int current, int cycle_size, bool* visited); // Conta ciclos simples em que tal vértice é o de menor valor
double get_max_flow (Graph* graph, int idOrigin, int idDestiny); // Obtém fluxo máximo entre dois vértices
void reset_flow_call (Graph* graph);                             // Chama o DFS que vai resetar os fluxos de todas as arestas
void reset_flow_DFS (Graph* graph, int current, bool* visited);  // Busca em profundidade que passa resetando os fluxos de todas as arestas
double add_flow (Graph* graph, int current, int goal, bool* visited, double max_flow);  // Obtém caminho aumentador entre dois vértices e o fluxo por este caminho
double get_min_path_with_stop (Graph* graph, int idOrigin, int idDestiny, int idStop);  // Retorna o caminho mínimo entre 2 pontos incluindo uma parada no meio
double get_min_path (Graph* graph, int idOrigin, int idDestiny); // Retorna o caminho mínimo entre 2 pontos
int djikstra_get_next (double* best, double* vels, int n);       // Retorna o índice do próximo vértice a ser explorado no Djikstra

// Print
void print_vertex (Vertex* v); // Printa as informações do vértice
void print_aresta (Aresta* a); // Printa as informações da aresta

/*========== List functions ==========*/

// Implementa lista:
//  - Duplamente encadeada
//  - Inserção ordenada (por idPoPsConectado, crescente)
Aresta* list_add_element (List* head, int idPoPsConectado, double velocidade); // Adiciona aresta à lista
void list_pair_elements (Aresta* list1, Aresta* list2);                        // Parea duas arestas, uma vez que são bidirecionais
void list_destroy (List* head);                                                // Libera a lista da RAM
// void list_remove_element (List node, int idPoPsConectado);
// void list_search_element (List node, int idPoPsConectado);
