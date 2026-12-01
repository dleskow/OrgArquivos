#include <stdio.h>  // FILE struct
#include <stdbool.h>

#ifndef CONN_FILE_STRUCT_HEADERS
#define CONN_FILE_STRUCT_HEADERS

#define NO_FILTER_CONN_INT -2
#define NO_FILTER_CONN_CHAR '*'

// 17 bytes
#define CONECTA_HEADER_SIZE 17
typedef struct {
	char status;   // Se está intacto
	int topoPilha; // Aponta para o topo da pilha
	int proxRRN;   // Próximo RRN a ser escrito
	int nroRegRem; // nº de registros removidos
	int nroPares;  // nº de pares guardados
} conectaPopsHeader;

// 18 bytes
#define CONECTA_REG_SIZE 18
typedef struct {
	char removido;         // Removido
	int encadeamentoPilha; // Próximo da pilha
	int idPoPs;            // Id PoPs
	int idPoPsConectado;   // Id do PoPs conectado
	int velocidade;        // Velocidade
	char unidadeMedida;    // Unidade de medida
} conectaPopsReg;

// Ajuda na manipulação do arquivo
typedef struct {
	char name[40];
	FILE* file;
	conectaPopsHeader head;
} conectaPopsFile;

// Modo como printa o registro
typedef enum {
	CONN_NORMAL = 1,
	CONN_MERGE = 2,
} conectaPrintMode;

#endif
