#include<stdio.h>

int main() {
	FILE* f = fopen("my_test.csv", "w");
	fprintf(f, "idPoPs,idPoPsConectado,velocidade,unidadeMedida\n");
	int n = 100;
	for (int i = 0; i < n; i++) {
		fprintf(f, "%d,%d,%d", i, i+1, 2*i);
		if (i < n/2)
			fprintf(f, ",A\n");
		else
			fprintf(f, ",B\n");
	}
	fclose(f);
	return 0;
}
