#include <stdio.h>  // FILE struct

// 17 bytes
#define HEADER_SIZE 17
typedef struct {
	char intact; // Se está intacto
	int stack;      // Aponta para o topo da pilha
	int proxRRN;    // Próximo RRN a ser escrito
	int nDelRegs;   // nº de registros removidos
	int nPairs;     // nº de pares guardados
} Header;

// 18 bytes
#define REG_SIZE 18
typedef struct {
	char rm;       // Removido
	int stack;     // Próximo da pilha
	int id;        // Id PoPs
	int idConn;    // Id do PoPs conectado
	int vel;       // Velocidade
	char unit;  // Unidade de medida
} Reg;

// Auxiliary
typedef struct {
	char name[40];
	FILE* file;
	Header head;
} popsFile;
