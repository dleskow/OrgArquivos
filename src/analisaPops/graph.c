#include "headers/graph.h"

/*
 * Função: create_graph
 * Visão geral: Cria grafo a partir dos arquivos
 * Entradas: (popsFile*) do arquivo Pops, (analysisField) de seu campo utilizado, (conectaPopsFile*) do arquivo conectaPops e (analysisField) de seu campo utilizado
 * Saída: (Graph) do grafo criado
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: fim do header (ambos)
 * Posição do cursor no arquivo após uso: 
 *		(popsFile):        fim do arquivo
 *		(conectaPopsFile): fim do arquivo, se tudo estiver coerente --> senão, fim do 1º registro com idPoPs maior que o maior idPoPs em (popsFile)
 * Observações: ambos os arquivos devem estar ordenados pelo campo idPoPs para correto funcionamento
 */
Graph create_graph (popsFile* pops_file, analysisFields pops_field, conectaPopsFile* conn_file, analysisFields conn_field) {
	// Para implementação futura, se acontecesse
	if (pops_field != ID_POPS || conn_field != ID_POPS) {
		printf("Funcionalidade não implementada para campos além de idPoPs\n");
		exit(0);
	}

	// Cria grafo --> Assume que o maior idPoPs existente é igual ao nroPoPs (implica sequencialidade)
	Graph graph;
	graph.n_vertex = 0; // Após preenchimento, deve se tornar pops_file->head.nroPoPs
	graph.vertex = (Vertex**)calloc(pops_file->head.nroPoPs, sizeof(Vertex*));

	// Percorre os arquivos
	long long int pops_pos = POPS_HEADER_SIZE;
	int conn_rrn = 0;
	popsReg pops_reg = {'0', 0, -1, -1, '$', '\0', '\0'};
	conectaPopsReg conn_reg = {'0', -1, -1, -1, -1, '$'};
	bool not_removed;
	// Adiciona todos os vértices
	for (long long int pos = POPS_HEADER_SIZE; pos < pops_file->head.proxByteOffset; pos += pops_reg.tamanhoRegistro) {
		not_removed = pops_reg_from_disk(pops_file, &pops_reg, COMPLETE);
		if (!not_removed) // Aka if removed
			continue;
		graph_add_vertex(&graph, &pops_reg); // Acrescenta vértice
	}

	// Adiciona todas as conexões
	for (int rrn = 0; rrn < conn_file->head.proxRRN; rrn++) {
		not_removed = conn_reg_from_disk(conn_file, &conn_reg);
		if (!not_removed) // Aka if removed
			continue;
		graph_add_connection(&graph, &conn_reg); // Acrescenta aresta
	}

	// Garante ordenação
	sort_by_fields((void**)graph.vertex, graph.n_vertex, NULL, GRAPH);
	return graph;
}

/*
 * Função: graph_add_vertex
 * Visão geral: Adiciona vértice ao grafo
 * Entradas: (Graph*) do grafo e (popsReg*) do registro sendo adicionado como vértice
 * Saída: --
 * Trabalha com disco: Não
 */
void graph_add_vertex (Graph* graph, popsReg* reg) {
	int i = graph->n_vertex++;
	graph->vertex[i] = (Vertex*)malloc(sizeof(Vertex));
	graph->vertex[i]->connections = NULL;
	graph->vertex[i]->idPoPs = reg->idPoPs;
	strcpy(graph->vertex[i]->siglaPais, reg->siglaPais);
	strcpy(graph->vertex[i]->nomePoPs , reg->nomePoPs );
	strcpy(graph->vertex[i]->nomePais , reg->nomePais );
}

/*
 * Função: graph_get_vertex
 * Visão geral: Pega o vértice do grafo com determinado idPoPs
 * Entradas: (Graph*) do grafo e (int) do idPoPs buscado
 * Saída: (Vertex*) do vértice pedido
 * Trabalha com disco: Não
 */
Vertex* graph_get_vertex (Graph* graph, int id) {
	// Evita seg fault em mal uso
	if (!graph->n_vertex)
		return NULL;

	int left = 0;
	int right = graph->n_vertex - 1;
	int middle = id <= graph->n_vertex ? id - 1 : (left + right) / 2; // Heurística: se idPoPs for contínuo, então índice = idPoPs-1
	
	// Busca binária
	while (left <= right) {
		if (graph->vertex[middle]->idPoPs == id)
			return graph->vertex[middle];
		if (graph->vertex[middle]->idPoPs < id)
			left = middle + 1;
		else
			right = middle - 1;
		middle = (left + right) / 2;
	}
	return NULL;
}

/*
 * Função: graph_add_connection
 * Visão geral: Adiciona aresta bidirecional ao grafo
 * Entradas: (Graph*) do grafo e (conectaPopsReg*) da conexão sendo adicionada
 * Saída: --
 * Trabalha com disco: Não
 */
void graph_add_connection (Graph* graph, conectaPopsReg* reg) {
	// Calcula velocidade
	double velocidade;
	if (reg->velocidade == -1 || reg->unidadeMedida == '$') // Qualquer NULO implica em velocidade NULO
		velocidade = -1;
	else // Converte velocidade para GBi/s
		velocidade = reg->unidadeMedida == 'G' ? (double)reg->velocidade : (double)reg->velocidade / 1024;

	// Adiciona conexões às listas
	Vertex* v;
	v = graph_get_vertex(graph, reg->idPoPs);
	if (v)
		list_add_element(&v->connections, reg->idPoPsConectado, velocidade);

	v = graph_get_vertex(graph, reg->idPoPsConectado);
	if (v)
		list_add_element(&v->connections, reg->idPoPs, velocidade);
}

/*
 * Função: print_graph
 * Visão geral: Printa o grafo no formato vértice e sua lista de arestas
 * Entradas: (Graph*) do grafo
 * Saída: --
 * Trabalha com disco: Não
 */
void print_graph (Graph* graph) {
	for (int i = 0; i < graph->n_vertex; i++) {
		// Printa o vértice
		print_vertex(graph->vertex[i]);

		// Printa todas as suas arestas
		for (Aresta* a = graph->vertex[i]->connections; a != NULL; a = a->next)
			print_aresta(a);
		printf("\n");
	}
}

int count_cycles (Graph* graph) {
	return 0;
}

int get_max_flow (Graph* graph, int idOrigin, int idDestiny) {
	return 0;
}

int get_min_path_with_stop (Graph* graph, int idOrigin, int idDestiny, int idStop) {
	return 0;
}

int get_min_path (Graph* graph, int idOrigin, int idDestiny) {
	return 0;
}
  
/*
 * Função: destroy_graph
 * Visão geral: Libera o grafo da RAM
 * Entradas: (Graph*) do grafo
 * Saída: --
 * Trabalha com disco: Não
 */
void destroy_graph (Graph* graph) {
	// Liberas as listas de arestas
	for (int i = 0; i < graph->n_vertex; i++) {
		if (graph->vertex[i]->connections) // Se houver lista
			list_destroy(&graph->vertex[i]->connections);
		free(graph->vertex[i]); // Libera os vértices
	}

	// Libera o array
	free(graph->vertex);
	graph->vertex = NULL;
	graph->n_vertex = 0;
}

/*
 * Função: print_vertex
 * Visão geral: Printa as informações do vértice
 * Entradas: (Vertex*) do vértice
 * Saída: --
 * Trabalha com disco: Não
 */
void print_vertex (Vertex* v) {
	// idPoPs
	printf("%d ", v->idPoPs);

	// nomePoPs
	if (v->nomePoPs[0] == '\0')
		printf("NULO ");
	else
		printf("%s ", v->nomePoPs);

	// nomePais
	if (v->nomePais[0] == '\0')
		printf("NULO ");
	else
		printf("%s ", v->nomePais);

	// siglaPais
	if (v->siglaPais[0] == '$')
		printf("NULO");
	else
		printf("%c%c", v->siglaPais[0], v->siglaPais[1]);
}

/*
 * Função: print_aresta
 * Visão geral: Printa as informações da aresta
 * Entradas: (Aresta*) da aresta
 * Saída: --
 * Trabalha com disco: Não
 */
void print_aresta (Aresta* a) {
	printf(" %d", a->idPoPsConectado);
	if (a->velocidade == -1)
		printf(" NULO");
	else
		printf(" %d Mbps", (int)(1024*a->velocidade));
}

/*========== Lista ==========*/
// - Duplamente encadeada
// - Inserção ordenada

/*
 * Função: list_add_element
 * Visão geral: Adiciona aresta à lista
 * Entradas: (List*) do início da lista, (int) e (double) de informações da aresta
 * Saída: --
 * Trabalha com disco: Não
 */
void list_add_element (List* head, int idPoPsConectado, double velocidade) {
	// Cria nova aresta
	Aresta* aresta = (Aresta*)malloc(sizeof(Aresta));
	aresta->idPoPsConectado = idPoPsConectado;
	aresta->velocidade = velocidade;

	// Insere na lista
	if (*head == NULL) { // Se lista vazia
		aresta->prev = NULL;
		aresta->next = NULL;
		*head = aresta;
		return;
	}

	Aresta* previous = NULL;
	Aresta* next = *head;
	// Percorre lista até encontrar a posição da inserção ordenada
	while (next && next->idPoPsConectado < idPoPsConectado) {
		previous = next;
		next = previous->next;
	}

	// Insere na posição correta
	aresta->prev = previous;
	aresta->next = next;
	if (previous) // Verifica inserção no início
		previous->next = aresta;
	else
		*head = aresta;
	if (next) // Verifica inserção em último
		next->prev = aresta;
}

/*
 * Função: list_destroy
 * Visão geral: Libera a lista da RAM
 * Entradas: (List*) do início da lista
 * Saída: --
 * Trabalha com disco: Não
 */
void list_destroy (List* head) {
	// Percorre a lista liberando os nós
	Aresta* current = NULL;
	Aresta* next = *head;
	while (next) {
		current = next;
		next = next->next;
		free(current);
	}

	// Segurança
	*head = NULL;
}
