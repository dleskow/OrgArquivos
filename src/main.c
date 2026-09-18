#include "headers/file_io.h"
#include "headers/file_search.h"
#include "headers/fornecidas.h"

int main(int argc, char* argv[]) {
	// Arquivo
	FILE* input;
	popsFile file;
	char name_input[40];
	// Funcionalidades
	int funct;
	// Argumentos das funcionalidades
	Reg empty_reg = (Reg){'0', -1, NO_FILTER_INT, NO_FILTER_INT, NO_FILTER_INT, NO_FILTER_CHAR};
	Reg filter, update;
	int searches, rrn;
	// Joga para a funcionalidade pedida
	while (scanf("%d", &funct) == 1) {
		switch (funct) {
		// .csv --> .bin
		case 1:
			scanf("%s%s", name_input, file.name);
			input = fopen(name_input, "r");
			if (!input) {
				printf("Falha no processamento do arquivo.\n");
				exit(0);
			}
			open_file(&file, "wb");
			create_file(input, &file);
			fclose(input);
			fclose(file.file);
			BinarioNaTela(file.name);
			break;
		// Printa tudo do .bin
		case 2:
			scanf("%s", file.name);
			open_file(&file, "rb");
			filter = empty_reg;
			search_by_field(&file, &filter, NULL, PRINT);
			fclose(file.file);
			break;
		// Print por valor do campo
		case 3:
			scanf("%s", file.name);
			open_file(&file, "rb");
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				filter = empty_reg;
				read_fields(&filter);
				search_by_field(&file, &filter, NULL, PRINT);
				printf("\n");
			}
			fclose(file.file);
			break;
		// Printa por RRN
		case 4:
			scanf("%s", file.name);
			open_file(&file, "rb");
			scanf("%d", &rrn);
			search_by_RRN(&file, rrn, PRINT);
			fclose(file.file);
			break;
		// Deleção por valor do campo
		case 5:
			scanf("%s", file.name);
			open_file(&file, "rb+"); // Reads and writes without truncating
			scanf("%d", &searches);
			// print_header(&file);
			for (int i = 0; i < searches; i++) {
				filter = empty_reg;
				read_fields(&filter);
				search_by_field(&file, &filter, NULL, DELETE);
			}
			fclose(file.file);
			BinarioNaTela(file.name);
			break;
		// Inserção de novos registros
		case 6:
			scanf("%s", file.name);
			open_file(&file, "rb+"); // Reads and writes without truncating
			file.head.status = '0';
			store_header(&file);
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				update = empty_reg;
				read_reg(&update);
				store_reg(&file, &update);
			}
			file.head.status = '1';
			store_header(&file);
			fclose(file.file);
			BinarioNaTela(file.name);
			break;
		// Update por valor do campo
		case 7:
			scanf("%s", file.name);
			open_file(&file, "rb+");
			scanf("%d", &searches);
			for (int i = 0; i < searches; i++) {
				filter = empty_reg;
				read_fields(&filter);
				update = empty_reg;
				read_fields(&update);
				search_by_field(&file, &filter, &update, UPDATE);
			}
			fclose(file.file);
			BinarioNaTela(file.name);
			break;
		default:
			printf("Erro: funcionalidade não reconhecida\n");
			break;
		}
	}
	return 0;
}
