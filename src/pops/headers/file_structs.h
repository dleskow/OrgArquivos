#include <stdio.h>  // FILE struct
#include <stdbool.h>

#ifndef POPS_FILE_STRUCT_HEADERS
#define POPS_FILE_STRUCT_HEADERS

#define NO_FILTER_POPS_INT -2
#define NO_FILTER_POPS_CHAR '*'
#define MAX_CAMPOS_VARIAVEIS 151

// 25 bytes
#define POPS_HEADER_SIZE 25

// 1 byte
#define INDEX_HEADER_SIZE 1

typedef struct {
	char status;                  // Se está intacto
	long long int topoLista;      // Aponta para o topo da lista de registros removidos
	long long int proxByteOffset; // Próximo offset onde escrever
	int nroRegRem;                // nº de registros removidos
	int nroPoPs;                  // nº de PoPs guardados
} popsHeader;

typedef struct {
	char status;                  // Se está intacto
} indexHeader;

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

typedef struct {
	int idPoPs; // Chave de busca, o idPoPs do registro
	long long int byteoffset; // Byte exato em relação ao princípio do arquivo onde ele começa
} indexReg;

// Ajuda na manipulação do arquivo de índice
typedef struct {
	char name[40];
	FILE* file;
	indexHeader head;
} indexFile;

// Ajuda na manipulação do arquivo de dados
typedef struct {
	char name[40];
	FILE* file;
	popsHeader head;
	indexFile index;
	char index_name[40];
} popsFile;

#endif
