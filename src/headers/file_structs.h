#include <stdio.h>  // FILE struct
#include <stdbool.h>

#ifndef FILE_STRUCT_HEADERS
#define FILE_STRUCT_HEADERS

#define NO_FILTER_INT -2
#define NO_FILTER_CHAR '*'

// 17 bytes
#define HEADER_SIZE 17
typedef struct {
	char status;   // Se está intacto
	int topoPilha; // Aponta para o topo da pilha
	int proxRRN;   // Próximo RRN a ser escrito
	int nroRegRem; // nº de registros removidos
	int nroPares;  // nº de pares guardados
} Header;

// 18 bytes
#define REG_SIZE 18
typedef struct {
	char removido;         // Removido
	int encadeamentoPilha; // Próximo da pilha
	int idPoPs;            // Id PoPs
	int idPoPsConectado;   // Id do PoPs conectado
	int velocidade;        // Velocidade
	char unidadeMedida;    // Unidade de medida
} Reg;

// Ajuda na manipulação do arquivo
typedef struct {
	char name[40];
	FILE* file;
	Header head;
} popsFile;

#endif
