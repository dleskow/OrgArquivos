#include "headers/graph.h"

Graph create_graph (popsFile* pops_file, analysisFields pops_fiels, conectaPopsFile* conn_file, analysisFields conn_fiels) {
	// Cria grafo --> Assume que o maior idPoPs existente é igual ao nroPoPs (implica sequencialidade)
	Graph graph;
	graph.n_vertex = pops_file->head.nroPoPs + 1; // Para tornar índice = idPoPs
	graph.vertex = (Vertex*)calloc(graph.n_vertex, sizeof(Vertex));

	// Percorre arquivos: para todo popsReg, lê todas suas conexões e vai salvando vértices e arestas
	long long int pops_pos = POPS_HEADER_SIZE;
	int conn_rrn = 0;
	popsReg pops_reg = {'0', 0, -1, -1, '$', '\0', '\0'};
	conectaPopsReg conn_reg = {'0', -1, -1, -1, -1, '$'};
	bool not_removed;

	while (pops_pos < pops_file->head.proxByteOffset) { // Enquanto não acabou popsFile
		// Lê popsReg, verifica remoção e printa
		not_removed = pops_reg_from_disk(pops_file, &pops_reg, COMPLETE);
		pops_pos += pops_reg.tamanhoRegistro;
		if (!not_removed) // Aka if removed
			continue;

		// Adiciona vértice
		graph_add_vertex(&graph, &pops_reg);

		// Lê todas suas conexões correspondentes
		do {
			// Printa o último conectaPopsReg lido, quando cabível
			if (not_removed && conn_reg.idPoPs == pops_reg.idPoPs)
				graph_add_connection(&graph, pops_reg.idPoPs, &conn_reg);

			// Lê o próximo conectaPopsReg somente se este já foi utilizado (ou se nunca será)
			if (conn_reg.idPoPs > pops_reg.idPoPs)
				continue;
			not_removed = conn_reg_from_disk(conn_file, &conn_reg);
			conn_rrn++;
		} while ((!not_removed || conn_reg.idPoPs <= pops_reg.idPoPs) && conn_rrn < conn_file->head.proxRRN); // (removido ou id <= procurado) e não acabou conectaPopsFile
	}
	return graph;
}

void graph_add_vertex (Graph* graph, popsReg* reg) {
	int i = reg->idPoPs;
	graph->vertex[i].connections = NULL;
	graph->vertex[i].idPoPs = reg->idPoPs;
	strcpy(graph->vertex[i].siglaPais, reg->siglaPais);
	strcpy(graph->vertex[i].nomePoPs , reg->nomePoPs );
	strcpy(graph->vertex[i].nomePais , reg->nomePais );
}

void graph_add_connection (Graph* graph, int id, conectaPopsReg* reg) {
	// Calcula velocidade
	double velocidade;
	if (reg->velocidade == -1 || reg->unidadeMedida == '$') // Qualquer NULO implica em velocidade NULO
		velocidade = -1;
	else // Converte velocidade para GBi/s
		velocidade = reg->unidadeMedida == 'G' ? (double)reg->velocidade : (double)reg->velocidade / 1024;

	// Adiciona conexão à lista
	list_add_element(&graph->vertex[id].connections, reg->idPoPsConectado, velocidade);
}

void print_graph (Graph* graph) {
	for (int i = 0; i < graph->n_vertex; i++) {
		if (!graph->vertex[i].idPoPs) // Se não existe o vértice (i.e. i = 0 ou apagado (não imlementado na criação, porém))
			continue;
		// Printa o vértice
		print_vertex(&graph->vertex[i]);

		// Printa todas as suas arestas
		for (Aresta* a = graph->vertex[i].connections; a != NULL; a = a->next)
			print_aresta(a);
		printf("\n");
	}
}

void destroy_graph (Graph* graph) {
	// Liberas as listas de arestas
	for (int i = 0; i < graph->n_vertex; i++)
		if (graph->vertex[i].connections) // Se houver lista
			list_destroy(&graph->vertex[i].connections);

	// Libera os vértices
	free(graph->vertex);
	graph->vertex = NULL;
	graph->n_vertex = 0;
}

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
// - Remoção arbitrária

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
