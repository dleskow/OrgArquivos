#ifndef POPS_AVL_STRUCTURE_HEADERS
#define POPS_AVL_STRUCTURE_HEADERS

#include <stdio.h>

#include "file_structs.h"

#define ERROR -1
#define VOID_VALUE 0
#define SUCCESS 1

typedef indexReg data;

struct avl_leaf{
    data info;
    int nHeight;
    struct avl_leaf *leftN;
    struct avl_leaf *rightN;
};

typedef struct avl_leaf BLeaf;

// Estrutura da árvore
struct avl_head {
    BLeaf *root;    // Primeiro elemento da árvore
    int avlSize;       // Quantidade de elementos na lista
    int avlHeight; // Altura da árvore
};

typedef struct avl_head* AVL;

AVL createAVL();
void freeAVL(AVL arv);

int AVLleavesCount(BLeaf* root);
int AVLHeight(BLeaf* root);

int add2AVL(AVL arv, BLeaf** root, data info);
int removeAVLLeaf(BLeaf** node, int value);
int removeAVLBranch(AVL arv, BLeaf** node);

int balanceMessyTree(AVL* pArv);
int pruneAndBalance(AVL* pArv, BLeaf** node);

BLeaf** consultAVL(AVL arv, int idPoPs);
int* AVL2LeveledArray(BLeaf* root);
void AVLseekandMap(BLeaf* node, int* seq, int ind);

void rotationLL(BLeaf** root);
void rotationRR(BLeaf** root);
void rotationLR(BLeaf** root);
void rotationRL(BLeaf** root);

void AVLrePrint(char ch, int q);
int AVLprintValue(int value, int mode);

void AVLfprintPreOrder(BLeaf* root, FILE* fp, int mode);
void AVLfprintInOrder(BLeaf* root, FILE* fp, int mode);
void AVLfprintPostOrder(BLeaf* root, FILE* fp);

void AVLDisplay(BLeaf* root, FILE* fp);

#endif
