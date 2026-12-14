/*
 * Trabalho de EDIII
 * Parte 3 - Grafos
 * Feito por:
 *	Dimitri Daniel Allan Leskow  - 13673426
 *	Gabriel Evangelista Ferreira - 16866830
 */

#include "conectaPops/headers/file_io.h"
#include "conectaPops/headers/file_search.h"
#include "pops/headers/file_io.h"
#include "pops/headers/file_search.h"
#include "pops/headers/index.h"
#include "analisaPops/headers/analysis.h"
#include "analisaPops/headers/graph.h"
#include "fornecidas.h"

int main(int argc, char* argv[]) {
	// Arquivos
	FILE* input;
	conectaPopsFile conn_file;
	popsFile pops_file;
	void* analysis_file;
	char name_input[40];
	// Funcionalidades
	int funct;
	// Argumentos das funcionalidades
	conectaPopsReg empty_conn_reg = (conectaPopsReg){'0', -1, NO_FILTER_CONN_INT, NO_FILTER_CONN_INT, NO_FILTER_CONN_INT, NO_FILTER_CONN_CHAR};
	conectaPopsReg conn_filter, conn_update;
	popsReg empty_pops_reg = (popsReg){'0', NO_FILTER_POPS_INT, -1, NO_FILTER_POPS_INT, .siglaPais = NO_FILTER_POPS_CHAR, .nomePoPs = NO_FILTER_POPS_CHAR, .nomePais = NO_FILTER_POPS_CHAR};
	popsReg pops_filter, pops_update;
	int searches, rrn;
	// Para as análises
	dataType type;
	analysisFields fields[MAX_ANALYSIS_FIELDS];
	Graph graph;
	int id1, id2, id3;
	double value;
	// Joga para a funcionalidade pedida
	while (scanf("%d", &funct) == 1) {
		switch (funct) {
		/* ========== AnalisaPoPs ========== */
		// Cria arquivos .bin ordenados a partir de .bin normais
		case 15:
			// Lê nomes de arquivos e tipo
			scanf("%s%d", name_input, &type);
			type == POPS ? strcpy(pops_file.name, name_input) : strcpy(conn_file.name, name_input);
			scanf("%s%d", name_input, &searches); // Apesar de estar copiando para a string name_input, o que está sendo copiado é o name_output
												//   que será usado nos métodos create_ordered_...()

			// Lê campos de ordenação
			for (int i = 0, index; i < searches; i++) {
				scanf("%d", &index);
				fields[index-1] = read_analysis_field();
			}
			fields[searches] = NONE; // Encerra array

			// Cria arquivo ordenado
			if (type == POPS)
				create_ordered_pops_file(&pops_file, name_input, fields);
			else
				create_ordered_conn_file(&conn_file, name_input, fields);

			// Mostra Checksum
			BinarioNaTela(name_input);
			break;

		// Printa a junção dos arquivos PoPs e ConectaPoPs: para cada PoPs, printa todas suas conexões
		case 16:
			// Lê nomes de arquivos e campo de junção
			scanf("%s", pops_file.name);
			fields[0] = read_analysis_field();
			scanf("%s", conn_file.name);
			fields[1] = read_analysis_field();

			// Abre arquivos
			open_pops_file(&pops_file, "rb");
			open_conn_file(&conn_file, "rb");

			// Printa a junção dos arquivos
			merge_files(&pops_file, fields[0], &conn_file, fields[1]);

			// Fecha os arquivos
			fclose(pops_file.file);
			fclose(conn_file.file);
			break;

		// Cria grafo a partir dos arquivos PoPs e ConectaPoPs e o printa
		case 17:
			// Lê nomes de arquivos e campo de junção
			scanf("%s", pops_file.name);
			fields[0] = read_analysis_field();
			scanf("%s", conn_file.name);
			fields[1] = read_analysis_field();

			// Abre arquivos
			open_pops_file(&pops_file, "rb");
			open_conn_file(&conn_file, "rb");

			// Cria o grafo e o printa
			graph = create_graph(&pops_file, fields[0], &conn_file, fields[1]);
			print_graph(&graph);

			// Fecha o grafo e os arquivos
			destroy_graph(&graph);
			fclose(pops_file.file);
			fclose(conn_file.file);
			break;

		// Conta ciclos no grafo criado
		case 18:
			// Lê nomes de arquivos e campo de junção
			scanf("%s", pops_file.name);
			fields[0] = read_analysis_field();
			scanf("%s", conn_file.name);
			fields[1] = read_analysis_field();

			// Abre arquivos
			open_pops_file(&pops_file, "rb");
			open_conn_file(&conn_file, "rb");

			// Cria o grafo e printa o número de ciclos
			graph = create_graph(&pops_file, fields[0], &conn_file, fields[1]);
			printf("Quantidade de ciclos: %d\n", count_cycles(&graph));

			// Fecha o grafo e os arquivos
			destroy_graph(&graph);
			fclose(pops_file.file);
			fclose(conn_file.file);
			break;

		// Calcula fluxo máximo entre vários pares de PoPs
		case 19:
			// Lê nomes de arquivos e campo de junção
			scanf("%s", pops_file.name);
			fields[0] = read_analysis_field();
			scanf("%s", conn_file.name);
			fields[1] = read_analysis_field();
			scanf("%d", &searches);

			// Abre arquivos
			open_pops_file(&pops_file, "rb");
			open_conn_file(&conn_file, "rb");

			// Cria o grafo e printa o fluxo máximo para cada par de PoPs
			graph = create_graph(&pops_file, fields[0], &conn_file, fields[1]);
			for (int i = 0; i < searches; i++) {
				scanf("%d%d%d", &id1, &id1, &id2); // Descarta o número da iteração...
				value = get_max_flow(&graph, id1, id2);
				printf("Fluxo máximo entre %d e %d: %d", id1, id2, (int)value);
				value != -1 ? printf(" Mbps\n") : printf("\n");
			}

			// Fecha o grafo e os arquivos
			destroy_graph(&graph);
			fclose(pops_file.file);
			fclose(conn_file.file);
			break;

		// Calcula caminho mínimo entre 2 PoPs com uma parada obrigatória
		case 20:
			// Lê nomes de arquivos e campo de junção
			scanf("%s", pops_file.name);
			fields[0] = read_analysis_field();
			scanf("%s", conn_file.name);
			fields[1] = read_analysis_field();
			scanf("%d", &searches);

			// Abre arquivos
			open_pops_file(&pops_file, "rb");
			open_conn_file(&conn_file, "rb");

			// Cria o grafo e printa o fluxo máximo para cada par de PoPs
			graph = create_graph(&pops_file, fields[0], &conn_file, fields[1]);
			for (int i = 0; i < searches; i++) {
				scanf("%d%d%d%d", &id1, &id1, &id2, &id3); // Descarta o número da iteração...
				value = get_min_path_with_stop(&graph, id1, id2, id3);
				printf("Comprimento do caminho entre %d e %d parando em %d: %d", id1, id2, id3, (int)value);
				value != -1 ? printf(" Mbps\n") : printf("\n");
			}

			// Fecha o grafo e os arquivos
			destroy_graph(&graph);
			fclose(pops_file.file);
			fclose(conn_file.file);
			break;

		/* ========== PoPs ========== */

		// .csv --> .bin
		case 8:
			// Abre arquivos
			scanf("%s%s", name_input, pops_file.name);
			input = fopen(name_input, "r");
			if (!input) {
				printf("Falha no processamento do arquivo.\n");
				exit(0);
			}
			open_pops_file(&pops_file, "wb");

			// Cria .bin
			create_pops_file(input, &pops_file); // Já salva o status = '1'

			// Fecha arquivos
			fclose(input);
			fclose(pops_file.file);

			// Mostra Checksum
			BinarioNaTela(pops_file.name);
			break;

		// Cria índice a partir do .bin
		case 9:
			// Lê nomes dos arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			
			// Cria índice e o salva
			create_pops_index(&pops_file);
			save_pops_index(&pops_file.index);
			free_pops_index(&pops_file.index);

			// Mostra Checksum
			BinarioNaTela(pops_file.index.name);
			break;

		// Printa tudo do .bin
		case 10:
			// Lê nome e abre arquivo
			scanf("%s", pops_file.name);
			open_pops_file(&pops_file, "rb");

			// Printa todo o arquivo
			pops_filter = empty_pops_reg;
			pops_search_by_field(&pops_file, &pops_filter, NULL, PRINT);

			// Fecha arquivo
			fclose(pops_file.file);
			break;

		// Printa todos que seguem o filtro utilizado
		case 11:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb");
			load_pops_index(&pops_file);

			// Faz as buscas e printa os encontrados
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				pops_filter = empty_pops_reg;
				read_pops_fields(&pops_filter);
				pops_search_by_field(&pops_file, &pops_filter, NULL, PRINT);
				printf("\n");
			}

			// Fecha arquivo e índice
			fclose(pops_file.file);
			free_pops_index(&pops_file.index);
			break;

		// Deleta todos que seguem o filtro utilizado
		case 12:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb+");
			load_pops_index(&pops_file);

			// Buscas e deleções
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				pops_filter = empty_pops_reg;
				read_pops_fields(&pops_filter);
				pops_search_by_field(&pops_file, &pops_filter, NULL, DELETE);
			}

			// Salva e fecha arquivo
			pops_file.head.status = '1';
			store_pops_header(&pops_file);
			fclose(pops_file.file);

			// Salva e fecha índice
			save_pops_index(&pops_file.index);
			free_pops_index(&pops_file.index);

			// Mostra checksum
			BinarioNaTela(pops_file.name);
			BinarioNaTela(pops_file.index.name);
			break;

		// Acrescenta registros
		case 13:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb+");
			load_pops_index(&pops_file);

			// Inserções
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				read_pops_reg(&pops_update);
				insert_pops_reg(&pops_file, &pops_update);
			}

			// Salva e fecha arquivo
			pops_file.head.status = '1';
			store_pops_header(&pops_file);
			fclose(pops_file.file);

			// Salva e fecha índice
			save_pops_index(&pops_file.index);
			free_pops_index(&pops_file.index);

			// Mostra checksum
			BinarioNaTela(pops_file.name);
			BinarioNaTela(pops_file.index.name);
			break;

		// Atualiza registros de acordo com um filtro
		case 14:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb+");
			load_pops_index(&pops_file);

			// Buscas e atualizações
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				pops_filter = empty_pops_reg;
				read_pops_fields(&pops_filter);

				pops_update = empty_pops_reg;
				read_pops_fields(&pops_update);

				pops_search_by_field(&pops_file, &pops_filter, &pops_update, UPDATE);
			}

			// Salva e fecha arquivo
			pops_file.head.status = '1';
			store_pops_header(&pops_file);
			fclose(pops_file.file);

			// Salva e fecha índice
			save_pops_index(&pops_file.index);
			free_pops_index(&pops_file.index);

			// Mostra checksum
			BinarioNaTela(pops_file.name);
			BinarioNaTela(pops_file.index.name);
			break;

		/* ========== ConectaPoPs ========== */
		// .csv --> .bin
		case 1:
			// Lê variáveis e abre arquivos
			scanf("%s%s", name_input, conn_file.name);
			input = fopen(name_input, "r");
			if (!input) {
				printf("Falha no processamento do arquivo.\n");
				exit(0);
			}
			open_conn_file(&conn_file, "wb");

			// Cria .bin
			create_conn_file(input, &conn_file);


			// Fecha arquivos
			fclose(input);
			fclose(conn_file.file);

			// Mostra checksum
			BinarioNaTela(conn_file.name);
			break;

		// Printa tudo do .bin
		case 2:
			// Lê variáveis e abre arquivos
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb");

			// Printa todo o arquivo
			conn_filter = empty_conn_reg;
			conn_search_by_field(&conn_file, &conn_filter, NULL, PRINT);

			// Fecha arquivo
			fclose(conn_file.file);
			break;

		// Print por valor do campo
		case 3:
			// Lê variáveis e abre arquivos
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb");

			// Faz as buscas e printa os encontrados
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				conn_filter = empty_conn_reg;
				read_conn_fields(&conn_filter);
				conn_search_by_field(&conn_file, &conn_filter, NULL, PRINT);
				printf("\n");
			}

			// Fecha arquivo
			fclose(conn_file.file);
			break;

		// Printa por RRN
		case 4:
			// Lê variáveis e abre arquivos
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb");

			// Faz a busca e printa o registro
			scanf("%d", &rrn);
			conn_search_by_RRN(&conn_file, rrn, PRINT);

			// Fecha arquivo
			fclose(conn_file.file);
			break;

		// Deleção por valor do campo
		case 5:
			// Lê variáveis e abre arquivos
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb+");

			// Buscas e deleções
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				conn_filter = empty_conn_reg;
				read_conn_fields(&conn_filter);
				conn_search_by_field(&conn_file, &conn_filter, NULL, DELETE);
			}

			// Salva e fecha arquivo
			conn_file.head.status = '1';
			store_conn_header(&conn_file);
			fclose(conn_file.file);

			// Mostra checksum
			BinarioNaTela(conn_file.name);
			break;

		// Inserção de novos registros
		case 6:
			// Lê variáveis e abre arquivos
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb+");

			// Inserções
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				conn_update = empty_conn_reg;
				read_conn_reg(&conn_update);
				insert_conn_reg(&conn_file, &conn_update);
			}

			// Salva e fecha arquivo
			conn_file.head.status = '1';
			store_conn_header(&conn_file);
			fclose(conn_file.file);

			// Mostra checksum
			BinarioNaTela(conn_file.name);
			break;

		// Atualiza registros de acordo com um filtro
		case 7:
			// Lê variáveis e abre arquivos
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb+");

			// Buscas e atualizações
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				conn_filter = empty_conn_reg;
				read_conn_fields(&conn_filter);

				conn_update = empty_conn_reg;
				read_conn_fields(&conn_update);

				conn_search_by_field(&conn_file, &conn_filter, &conn_update, UPDATE);
			}

			// Salva e fecha arquivo
			conn_file.head.status = '1';
			store_conn_header(&conn_file);
			fclose(conn_file.file);

			// Mostra checksum
			BinarioNaTela(conn_file.name);
			break;

		default:
			printf("Erro: funcionalidade não reconhecida\n");
			break;
		}
	}
	return 0;
}
