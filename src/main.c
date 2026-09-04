#include "headers/file_io.h"

int main(int argc, char* argv[]) {
	FILE* input;
	popsFile file;
	char name_input[40];
	int funct; // Funcionalidades
	while (scanf("%d", &funct) == 1) {
		switch (funct) {
		case 1:
			scanf("%s%s", name_input, file.name);
			input = fopen(name_input, "r");
			file.file = fopen(file.name, "w");
			if (!input || !file.file) {
				printf("Error opening file\n");
				exit(0);
			}
			create_file(input, &file);
			fclose(input);
			fclose(file.file);
			break;
		default:
			printf("Erro: funcionalidade não reconhecida\n");
			break;
		}
	}
	return 0;
}
