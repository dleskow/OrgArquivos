/*
 * Trabalho de EDIII
 * Parte 2 - Índices Simples
 * Feito por:
 *	Dimitri Daniel Allan Leskow  - 13673426
 *	Gabriel Evangelista Ferreira - 16866830
 */

#include "conectaPops/headers/file_io.h"
#include "conectaPops/headers/file_search.h"
#include "pops/headers/file_io.h"
#include "pops/headers/file_search.h"
#include "pops/headers/index.h"
#include "fornecidas.h"

int main(int argc, char* argv[]) {
	// Arquivos
	FILE* input;
	conectaPopsFile conn_file;
	popsFile pops_file;
	indexFile index_file;
	char name_input[40];
	// Funcionalidades
	int funct;
	// Argumentos das funcionalidades
	conectaPopsReg empty_conn_reg = (conectaPopsReg){'0', -1, NO_FILTER_CONN_INT, NO_FILTER_CONN_INT, NO_FILTER_CONN_INT, NO_FILTER_CONN_CHAR};
	conectaPopsReg conn_filter, conn_update;
	popsReg empty_pops_reg = (popsReg){'0', NO_FILTER_POPS_INT, -1, NO_FILTER_POPS_INT, .siglaPais = NO_FILTER_POPS_CHAR, .nomePoPs = NO_FILTER_POPS_CHAR, .nomePais = NO_FILTER_POPS_CHAR};
	popsReg pops_filter, pops_update;
	int searches, rrn;
	// Joga para a funcionalidade pedida
	while (scanf("%d", &funct) == 1) {
		switch (funct) {
		/* ========== PoPs ========== */
		// .csv --> .bin
		case 8:
			scanf("%s%s", name_input, pops_file.name);
			input = fopen(name_input, "r");
			if (!input) {
				printf("Falha no processamento do arquivo.\n");
				exit(0);
			}
			open_pops_file(&pops_file, "wb");
			create_pops_file(input, &pops_file);

			fclose(input);
			fclose(pops_file.file);

			BinarioNaTela(pops_file.name);
			break;
		case 9:
			scanf("%s%s", name_input, index_file.name);

			// Quero pensar em outra maneira de fazer isso, porque por enquanto está ruim
			if (strcmp(name_input, pops_file.name) == 0) {
				open_pops_file(&pops_file, "rb");

				// Criação do arquivo de índice e atribuição dos dados deste aos respectivos campos da struct popsFile dentro de create_index_file
				open_index_file(&index_file, "wb");
				create_index_file(&pops_file, &index_file);

				fclose(pops_file.file);
				fclose(pops_file.index.file);
				BinarioNaTela(pops_file.index.name);
			}
			break;
		case 10:
			scanf("%s", pops_file.name);
			open_pops_file(&pops_file, "rb");
			pops_filter = empty_pops_reg;
			pops_search_by_field(&pops_file, &pops_filter, NULL, PRINT);
			fclose(pops_file.file);
			break;
		/* ========== ConectaPoPs ========== */
		// .csv --> .bin
		case 1:
			scanf("%s%s", name_input, conn_file.name);
			input = fopen(name_input, "r");
			if (!input) {
				printf("Falha no processamento do arquivo.\n");
				exit(0);
			}
			open_conn_file(&conn_file, "wb");
			create_conn_file(input, &conn_file);
			fclose(input);
			fclose(conn_file.file);
			BinarioNaTela(conn_file.name);
			break;
		// Printa tudo do .bin
		case 2:
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb");
			conn_filter = empty_conn_reg;
			conn_search_by_field(&conn_file, &conn_filter, NULL, PRINT);
			fclose(conn_file.file);
			break;
		// Print por valor do campo
		case 3:
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb");
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				conn_filter = empty_conn_reg;
				read_conn_fields(&conn_filter);
				conn_search_by_field(&conn_file, &conn_filter, NULL, PRINT);
				printf("\n");
			}
			fclose(conn_file.file);
			break;
		// Printa por RRN
		case 4:
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb");
			scanf("%d", &rrn);
			conn_search_by_RRN(&conn_file, rrn, PRINT);
			fclose(conn_file.file);
			break;
		// Deleção por valor do campo
		case 5:
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb+"); // Reads and writes without truncating
			scanf("%d", &searches);
			// print_conn_header(&conn_file);
			for (int i = 0; i < searches; i++) {
				conn_filter = empty_conn_reg;
				read_conn_fields(&conn_filter);
				conn_search_by_field(&conn_file, &conn_filter, NULL, DELETE);
			}
			fclose(conn_file.file);
			BinarioNaTela(conn_file.name);
			break;
		// Inserção de novos registros
		case 6:
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb+"); // Reads and writes without truncating
			conn_file.head.status = '0';
			store_conn_header(&conn_file);
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				conn_update = empty_conn_reg;
				read_conn_reg(&conn_update);
				store_conn_reg(&conn_file, &conn_update);
			}
			conn_file.head.status = '1';
			store_conn_header(&conn_file);
			fclose(conn_file.file);
			BinarioNaTela(conn_file.name);
			break;
		// Update por valor do campo
		case 7:
			scanf("%s", conn_file.name);
			open_conn_file(&conn_file, "rb+");
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				conn_filter = empty_conn_reg;
				read_conn_fields(&conn_filter);
				conn_update = empty_conn_reg;
				read_conn_fields(&conn_update);
				conn_search_by_field(&conn_file, &conn_filter, &conn_update, UPDATE);
			}
			fclose(conn_file.file);
			BinarioNaTela(conn_file.name);
			break;
		default:
			printf("Erro: funcionalidade não reconhecida\n");
			break;
		}
	}
	return 0;
}
