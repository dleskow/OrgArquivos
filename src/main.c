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
	popsReg empty_pops_reg = (popsReg){'0', NO_FILTER_POPS_INT, -1, NO_FILTER_POPS_INT, {NO_FILTER_POPS_CHAR}, {NO_FILTER_POPS_CHAR}, {NO_FILTER_POPS_CHAR}};
	popsReg pops_filter, pops_update;
	int searches, rrn;
	// Joga para a funcionalidade pedida
	while (scanf("%d", &funct) == 1) {
		switch (funct) {
		/* ========== PoPs ========== */
		// TODO: Revisar em detalhes as chamadas aqui na main: status bem gerenciado, arquivos abertos nos modos certos, arquivos fechados etc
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
		// Cria índice a partir do .bin
		case 9:
			scanf("%s%s", pops_file.name, index_file.name);

			// Abre o arquivo pops para leitura
			open_pops_file(&pops_file, "rb");

			// Abre a monta o arquivo de índice
			open_index_file(&index_file, "wb");
			create_pops_index_file(&pops_file, &index_file);

			// Fecha todos os arquivos
			fclose(pops_file.file);
			fclose(pops_file.index.file);

			// Arquivo
			BinarioNaTela(pops_file.index.name);
			break;
		// Printa tudo do .bin
		case 10:
			scanf("%s", pops_file.name);

			// Abre o arquivo pops
			open_pops_file(&pops_file, "rb");

			// Busca por todo o arquivo utilizando um filtro vazio de maneira a printar todos os registros (não utiliza AVL)
			pops_filter = empty_pops_reg;
			pops_search_by_field(&pops_file, &pops_filter, NULL, PRINT, NULL);

			// Fecha o arquivo pops
			fclose(pops_file.file);
			break;
		// Printa todos que seguem o filtro utilizado
		case 11:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb");
			open_index_file(&(pops_file.index), "rb");

			scanf("%d", &searches);
			
			// Reúne todas as buscas utilizando uma única AVL
			// Seleciona a consulta sem modificar os arquivos.
			pops_searches(&pops_file, searches, PRINT);

			// Fecha arquivos
			fclose(pops_file.file);
			fclose(pops_file.index.file);
			break;
		// Apaga todos que seguem o filtro utilizado
		case 12:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb+");
			open_index_file(&pops_file.index, "rb+");

			scanf("%d", &searches);

			// Reúne todos as deleções em uma busca
			pops_searches(&pops_file, searches, DELETE);

			// Fecha arquivos
			pops_file.head.status = '1';
			store_pops_header(&pops_file);
			fclose(pops_file.file);
			fclose(pops_file.index.file);

			// Mostra checksum
			BinarioNaTela(pops_file.name);
			BinarioNaTela(pops_file.index.name);
			break;
		// Acrescenta registros
		case 13:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb+");
			open_index_file(&pops_file.index, "rb+");
			scanf("%d", &searches);

			// Reúne todos as inserções em uma chamada
			pops_insertions(&pops_file, searches);

			// Fecha arquivos
			pops_file.head.status = '1';
			store_pops_header(&pops_file);
			fclose(pops_file.file);
			fclose(pops_file.index.file);

			// Mostra checksum
			BinarioNaTela(pops_file.name);
			BinarioNaTela(pops_file.index.name);
			break;
		// Atualiza registros de acordo com um filtro
		case 14:
			// Lê variáveis e abre arquivos
			scanf("%s%s", pops_file.name, pops_file.index.name);
			open_pops_file(&pops_file, "rb+");
			open_index_file(&index_file, "rb+");
			scanf("%d", &searches);

			// Buscas e atualizações
			for (int i = 0; i < searches; i++) {
				pops_filter = empty_pops_reg;
				read_pops_fields(&pops_filter);
				pops_update = empty_pops_reg;
				read_pops_fields(&pops_update);
				// ALTERADO: mantém a busca sequencial enquanto a manutenção do índice está pendente.
				pops_search_by_field(&pops_file, &pops_filter, &pops_update, UPDATE, NULL);
			}

			// Encerra: fecha arquivos
			pops_file.head.status = '1';
			store_pops_header(&pops_file);
			fclose(pops_file.file);
			// TODO: devolver próxima linha
			// fclose(pops_file.index.file);

			// Mostra checksum
			BinarioNaTela(pops_file.name);
			// TODO: devolver próxima linha
			// BinarioNaTela(pops_file.index.name);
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
