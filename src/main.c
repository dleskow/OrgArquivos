#include<stdio.h>

int main(int argc, char* argv[]) {
	FILE* database;
	// Aceita arquivo pela linha de comando; else, abre o padrão
	if (argc > 2) {
		printf("Not sure what are you trying to do...\n");
		return 0;
	}
	if (argc == 2)
		database = fopen(argv[1], "r");
	else 
		database = fopen("conectaPoPs.csv", "r");
	if (!database) {
		printf("Failed to open file\n");
		exit(0);
	}
	return 0;
}
