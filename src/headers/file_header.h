#include<stdbool.h>

// 17 bytes
typedef struct {
	bool status;
	int topoPilha;
	int proxRRN;
	int nroRegRem;
	int nroPares;
} Header;

// 18 bytes
typedef struct {
	char removido;
	int encadeamentoPilha;
	int idPoPs;
	int idPoPsConectado;
	int velocidade;
	char unidadeMedida[1];
} Reg;
