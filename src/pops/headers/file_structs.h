#include <stdio.h>  // FILE struct
#include <stdbool.h>

#ifndef POPS_FILE_STRUCT_HEADERS
#define POPS_FILE_STRUCT_HEADERS

#define NO_FILTER_POPS_INT -2
#define NO_FILTER_POPS_CHAR '*'
#define MAX_CAMPOS_VARIAVEIS 151

// 25 bytes
#define POPS_HEADER_SIZE 25
typedef struct {
	char status;                  // Se está intacto
	long long int topoLista;      // Aponta para o topo da lista de registros removidos
	long long int proxByteOffset; // Próximo offset onde escrever
	int nroRegRem;                // nº de registros removidos
	int nroPoPs;                  // nº de PoPs guardados
} popsHeader;

#define STR_SEPARATOR '|'
typedef struct {
	char removido;                       // Removido
	int tamanhoRegistro;                 // Tamanho do registro
	long long int encadeamentoLista;     // Próximo da lista
	int idPoPs;                          // Id PoPs
	char siglaPais[2];                   // Sigla do país
	char nomePoPs[MAX_CAMPOS_VARIAVEIS]; // Nome do PoPs
	char nomePais[MAX_CAMPOS_VARIAVEIS]; // Nome do país
} popsReg;

// Ajuda na manipulação do índice
typedef struct {
	char status;  // Cabeçalho
	FILE* file;
	char name[40];
} popsIndex;

// Ajuda na manipulação do arquivo
typedef struct {
	char name[40];
	FILE* file;
	popsIndex index_name[40];
	popsHeader head;
	popsIndex index;
} popsFile;

#endif
