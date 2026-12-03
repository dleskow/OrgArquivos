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
// DEBUG: if (pops_reg.idPoPs > 20) // Reduz número de vértices para conseguir contar ciclos na mão e comparar =D
// DEBUG: 	break;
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
 * Saída: (int) do índice com o vértice pedido
 * Trabalha com disco: Não
 */
int graph_get_vertex (Graph* graph, int id) {
	// Evita seg fault em mal uso
	if (!graph->n_vertex)
		return -1;

	int left = 0;
	int right = graph->n_vertex - 1;
	int middle = id <= graph->n_vertex ? id - 1 : (left + right) / 2; // Heurística: se idPoPs for contínuo, então índice = idPoPs-1
	
	// Busca binária
	while (left <= right) {
		if (graph->vertex[middle]->idPoPs == id)
			return middle;
		if (graph->vertex[middle]->idPoPs < id)
			left = middle + 1;
		else
			right = middle - 1;
		middle = (left + right) / 2;
	}
	return -1;
}

/*
 * Função: graph_add_connection
 * Visão geral: Adiciona aresta bidirecional ao grafo, quando cabível
 * Entradas: (Graph*) do grafo e (conectaPopsReg*) da conexão sendo adicionada
 * Saída: --
 * Trabalha com disco: Não
 */
void graph_add_connection (Graph* graph, conectaPopsReg* reg) {
	// Calcula velocidade
	double velocidade;
	if (reg->velocidade == -1 || reg->unidadeMedida == '$') // Qualquer NULO implica em velocidade NULO --> Aresta não faz sentido
		return;
	velocidade = reg->unidadeMedida == 'G' ? (double)reg->velocidade : (double)reg->velocidade / 1024; // Converte velocidade para GBi/s

	// Pega vértices
	int v1, v2;
	Aresta* l1 = NULL;
	Aresta* l2 = NULL;
	v1 = graph_get_vertex(graph, reg->idPoPs);
	v2 = graph_get_vertex(graph, reg->idPoPsConectado);

	if (v1 == -1 || v2 == -1) // Se algum vértice não existe, não acrescenta aresta
		return;

	// Acrescenta e parea arestas
	l1 = list_add_element(&graph->vertex[v1]->connections, reg->idPoPsConectado, velocidade);
	l2 = list_add_element(&graph->vertex[v2]->connections, reg->idPoPs, velocidade);
	list_pair_elements(l1, l2);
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

/*
 * Função: count_cycles
 * Visão geral: Conta ciclos simples no grafo não orientado
 * Entradas: (Graph*) do grafo
 * Saída: --
 * Trabalha com disco: Não
 */
int count_cycles (Graph* graph) {
	// Utiliza DFS + backtracking para evitar contagem múltipla
	int cycles = 0;
	bool* visited = (bool*)calloc(graph->n_vertex, sizeof(bool));

	// Conta os ciclos
	for (int i = 0; i < graph->n_vertex; i++) {
		cycles += find_cycles(graph, i, i, 1, visited);
	}

	// Retorna
	free(visited);
	return cycles / 2;
}

/*
 * Função: count_cycles
 * Visão geral: Conta ciclos simples em que tal vértice é o de menor valor
 * Entradas: (Graph*) do grafo, (int) da origem/vértice de menor valor, (int) do vértice atual, (int) do tamanho atual do ciclo e (bool*) do array de vértices visitados
 * Saída: (int) com o número de ciclos simples em que (int) origin é o elemento de menor valor
 * Trabalha com disco: Não
 */
int find_cycles (Graph* graph, int origin, int current, int cycle_size, bool* visited) {
	visited[current] = true;
	int index;
	int n_cycles = 0;
	for (Aresta* a = graph->vertex[current]->connections; a != NULL; a = a->next) {
		// Pega índice e verifica se fechou um ciclo
		index = graph_get_vertex(graph, a->idPoPsConectado);
		if (index == origin && cycle_size >= 3) {
			n_cycles += 1;
			continue;
		}

		// Continua a busca em profundidade
		if (visited[index] || index <= origin) // Se já foi visitado, ou no sentido errado, ignora
			continue;
		// Soma os ciclos encontrados
		n_cycles += find_cycles(graph, origin, index, cycle_size + 1, visited);
	}
	visited[current] = false;
	return n_cycles;
}

/*
 * Função: get_max_flow
 * Visão geral: Obtém fluxo máximo entre dois vértices
 * Entradas: (Graph*) do grafo e (int) dos ids de origem e destino
 * Saída: (double) fluxo máximo em Mbps, ou -1 se nulo
 * Trabalha com disco: Não
 */
double get_max_flow (Graph* graph, int idOrigin, int idDestiny) {
	// Algoritmo de Ford-Fulkerson

	// Inicializa e corrije variáveis
	double max_flow = 0;
	idOrigin  = graph_get_vertex(graph, idOrigin );
	idDestiny = graph_get_vertex(graph, idDestiny);
	if (idOrigin == -1 || idDestiny == -1)  // Se algum vértice não existe
		return -1;
	bool* visited = (bool*)calloc(graph->n_vertex, sizeof(bool));
	// Inicializa fluxos
	reset_flow_call(graph);

	// Enquanto houver caminho, ir aumentando o fluxo
	double added_flow;
	for (double added_flow = 0; true; max_flow += added_flow) {
		added_flow = add_flow(graph, idOrigin, idDestiny, visited, -1);
		if (added_flow == -1) // Condição de parada: não existir mais caminho aumentador
			break;
	}

	// Encerra e retorna
	free(visited);
	if (!max_flow)
		return -1;
	return 1024.0 * max_flow;
}

/*
 * Função: add_flow
 * Visão geral: Obtém caminho aumentador entre dois vértices e o fluxo por este caminho
 * Entradas: (Graph*) do grafo, (int) dos ids de origem e destino, (bool*) array de vértices visitados e (double) do fluxo máximo por este caminho
 * Saída: (double) fluxo máximo do caminho encontrado, em Gbps
 * Trabalha com disco: Não
 */
double add_flow (Graph* graph, int current, int goal, bool* visited, double max_flow) {
	visited[current] = true;
	int index;
	double result = -1;
	double current_max_flow;
	// Procura caminho aumentador por DFS
	for (Aresta* a = graph->vertex[current]->connections; a != NULL; a = a->next) {
		// Pega índice e verifica se já foi visitado ou se há fluxo disponível
		index = graph_get_vertex(graph, a->idPoPsConectado);
		if (visited[index] || !a->available_flow)
			continue;

		// Verifica se encontrou
		current_max_flow = (max_flow == -1 || a->available_flow < max_flow) ? a->available_flow : max_flow; // Passa o máximo de fluxo possível
		if (index == goal) {
// DEBUG: printf("Found a way! (%lf)\n", current_max_flow);
// DEBUG: printf("\tReturning... %d-%d %lf/%lf <- ", graph->vertex[current]->idPoPs, graph->vertex[index]->idPoPs, a->available_flow, a->velocidade);
			a->available_flow -= current_max_flow;
			if (a->pair)
				a->pair->available_flow -= current_max_flow;
// DEBUG: printf("%lf/%lf\n", a->available_flow, a->velocidade);
			visited[current] = false; // Reseta o array
			return current_max_flow;
		}

		// Chamada recursiva
		result = add_flow(graph, index, goal, visited, current_max_flow);
		// Se encontrou, atualiza o fluxo disponível na aresta e continua a voltar o caminho
		if (result != -1) {
// DEBUG: printf("\tReturning... %d-%d %lf/%lf <- ", graph->vertex[current]->idPoPs, graph->vertex[index]->idPoPs, a->available_flow, a->velocidade);
			a->available_flow -= result;
			if (a->pair)
				a->pair->available_flow -= result;
// DEBUG: printf("%lf/%lf\n", a->available_flow, a->velocidade);
			visited[current] = false; // Reseta o array
			return result;
		}
	}

	// Se nada encontrou, retorna -1
	visited[current] = false; // Reseta o array
	return -1;
}

// TODO: Modularizar e juntar com a contagem de ciclos
/*
 * Função: reset_flow_call
 * Visão geral: Chama o DFS que vai resetar os fluxos de todas as arestas
 * Entradas: (Graph*) do grafo
 * Saída: --
 * Trabalha com disco: Não
 */
void reset_flow_call (Graph* graph) {
	bool* visited = (bool*)calloc(graph->n_vertex, sizeof(bool));
	for (int i = 0; i < graph->n_vertex; i++)
		if (!visited[i])
			reset_flow_DFS(graph, i, visited);
	free(visited);
}

// TODO: Modularizar e juntar com a contagem de ciclos
/*
 * Função: reset_flow_DFS
 * Visão geral: Busca em profundidade que passa resetando os fluxos de todas as arestas
 * Entradas: (Graph*) do grafo, (int) do vértice atual e (bool*) do array de visitados
 * Saída: --
 * Trabalha com disco: Não
 */
void reset_flow_DFS (Graph* graph, int current, bool* visited) {
	visited[current] = true;
	int index;
	// Percorre o grafo em profundidade resetando o fluxo das arestas
	for (Aresta* a = graph->vertex[current]->connections; a != NULL; a = a->next) {
		// Reseta fluxo
		a->available_flow = a->velocidade;

		// Pega índice e verifica se já foi visitado
		index = graph_get_vertex(graph, a->idPoPsConectado);
		if (visited[index])
			continue;

		// Chamada recursiva = DFS
		reset_flow_DFS(graph, index, visited);
	}
}

/*
 * Função: get_min_path_with_stop
 * Visão geral: Retorna o caminho mínimo entre 2 pontos incluindo uma parada no meio
 * Entradas: (Graph*) do grafo, (int) da origem, (int) do destino e (int) da parada
 * Saída: (double) do caminho mínimo pedido em Mbps, ou -1 se não existe
 * Trabalha com disco: Não
 */
double get_min_path_with_stop (Graph* graph, int idOrigin, int idDestiny, int idStop) {
	double vel1, vel2;
	// Calcula os dois caminhos
	vel1 = get_min_path(graph, idOrigin, idStop   );
	if (vel1 == -1)
		return -1;

	vel2 = get_min_path(graph, idStop,   idDestiny);
	if (vel2 == -1)
		return -1;
	
	// Retorna o total em Mbps
	return 1024.0 * (vel1 + vel2);
}

/*
 * Função: get_min_path
 * Visão geral: Retorna o caminho mínimo entre 2 pontos
 * Entradas: (Graph*) do grafo, (int) da origem e (int) do destino
 * Saída: (double) do caminho mínimo pedido em Gbps, ou -1 se não existe
 * Trabalha com disco: Não
 */
double get_min_path (Graph* graph, int idOrigin, int idDestiny) {
	// Algoritmo de Djikstra

	// Arrays de melhores valores e valores atuais
	double* best = (double*)malloc(graph->n_vertex * sizeof(double));
	double* vels = (double*)malloc(graph->n_vertex * sizeof(double));
	for (int i = 0; i < graph->n_vertex; i++) {
		best[i] = -1;
		vels[i] = -1;
	}

	// O algoritmo em si
	double path;
	int current = graph_get_vertex(graph, idOrigin);
	int goal    = graph_get_vertex(graph, idDestiny);
	if (current == -1 || goal == -1) // Se algum vértice não existe
		return -1;
	int index;
// DEBUG: printf("%d->%d\n", idOrigin, idDestiny, current, goal);
	best[current] = 0;
	for (int i = 0; i < graph->n_vertex; i++) {
// DEBUG: printf("Current=%d, goal=%d\n", graph->vertex[current]->idPoPs, graph->vertex[goal]->idPoPs);
		// Verifica novas opções de caminho mínimo
		for (Aresta* a = graph->vertex[current]->connections; a != NULL; a = a->next) {
			// Pega índice e verifica se já está fixo
			index = graph_get_vertex(graph, a->idPoPsConectado);
			if (best[index] != -1)
				continue;

			// Atualiza
			path = best[current] + a->velocidade;
			if (vels[index] == -1 || path < vels[index])
				vels[index] = path;
// DEBUG: printf("\tCurrent=%d=%3d\n", a->idPoPsConectado, (int)(1024.0*vels[index]));
		}
// DEBUG: printf("Vec: ");
// DEBUG: for (int i = 0; i < graph->n_vertex; i++)
// DEBUG: 	if (best[i] == -1 && vels[i] != -1)
// DEBUG: 		printf("%d=%d ", graph->vertex[i]->idPoPs, (int)(1024.0*vels[i]));
// DEBUG: printf("\n");

		// Pega o próximo e verifica se acabou
		current = djikstra_get_next(best, vels, graph->n_vertex);
		if (current == -1) // Se não há mais para onde ir, encerra
			break;
// DEBUG: printf("current <- %d\n", graph->vertex[current]->idPoPs);

		// Explora o próximo
		best[current] = vels[current];
		if (current == goal)
			break;
	}

	// Encerra busca e retorna o encontrado
	path = best[goal]; // Salva antes do free
	free(best);
	free(vels);
// DEBUG: printf("========== Min_path=%lf ==========\n", path);
	return path;
}

/*
 * Função: djikstra_get_next
 * Visão geral: Retorna o índice do próximo vértice a ser explorado no Djikstra
 * Entradas: (double*) do array de melhores/fixos, (double*) do array de velocidades e (int) do número de vértices
 * Saída: (int) com o índice do próximo vértice a ser fixado
 * Trabalha com disco: Não
 */
int djikstra_get_next (double* best, double* vels, int n) {
	int min_i = -1;
	double min = -1;

	// Seleciona o mínimo ainda não fixo
	for (int i = 0; i < n; i++) {
		if (best[i] != -1 || vels[i] == -1) // Se não houver conexão com os vértices restantes, retorna -1
			continue;
		if (min == -1) {
			min = vels[i];
			min_i = i;
		}
		else if (vels[i] < min) {
			min = vels[i];
			min_i = i;
		}
	}

	return min_i;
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

	// Libera o grafo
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
 * Saída: (Aresta*) do elemento novo
 * Trabalha com disco: Não
 */
Aresta* list_add_element (List* head, int idPoPsConectado, double velocidade) {
	// Cria nova aresta
	Aresta* aresta = (Aresta*)malloc(sizeof(Aresta));
	aresta->idPoPsConectado = idPoPsConectado;
	aresta->velocidade = velocidade;
	// Variáveis relacionadas a fluxo
	aresta->available_flow = 0.0;
	aresta->pair = NULL;

	// Insere na lista
	if (*head == NULL) { // Se lista vazia
		aresta->prev = NULL;
		aresta->next = NULL;
		*head = aresta;
		return aresta;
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

	return aresta;
}

/*
 * Função: list_pair_elements
 * Visão geral: Parea duas arestas, uma vez que são bidirecionais
 * Entradas: (List*) das duas listas
 * Saída: --
 * Trabalha com disco: Não
 */
void list_pair_elements (Aresta* list1, Aresta* list2) {
	list1->pair = list2;
	list2->pair = list1;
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
