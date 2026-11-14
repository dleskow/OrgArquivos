#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "headers/avl_structure.h"

#define ERROR -1
#define VOinfo_VALUE 0
#define SUCCESS 1

AVL createAVL() {
    AVL arv = (AVL) malloc(sizeof(struct avl_head));
    if (arv != NULL) {
        arv->root = NULL;
        arv->avlSize = 0;
    }
    return arv;
}

void freeAVL(AVL arv) {
    if (arv->root == NULL)
        return;
    removeAVLBranch(arv, &(arv->root));
    free(arv);
}

int AVLleavesCount(BLeaf* root) {
    if (root == NULL)
        return 0;
    int left_count = AVLleavesCount(root->leftN);
    int right_count = AVLleavesCount(root->rightN);
    return(left_count + right_count + 1);
}

int AVLHeight(BLeaf* root) {
    if (root == NULL)
        return 0;
    int h_left = AVLHeight(root->leftN);
    int h_right = AVLHeight(root->rightN);
    if (h_left > h_right)
        return (h_left + 1);
    else
        return(h_right + 1);
}

int bFactor(BLeaf* node){
    return labs(AVLHeight(node->leftN) - AVLHeight(node->rightN));
}

int add2AVL(AVL arv, BLeaf** root, data info) {
    int res;
    if(*root == NULL) { //árvore vazia ou nó folha
        BLeaf* newN;
        newN = (BLeaf*)malloc(sizeof(BLeaf));
        if(newN == NULL)
            return 0;
        newN->info = info;
        newN->rightN = NULL;
        newN->leftN = NULL;
        *root = newN;
        printf("\n\n----[INSERTION]----\n");
        AVLDisplay(arv->root, stdout);
        return 1;
    }

    BLeaf* cur = *root;
    if (info.idPoPs < cur->info.idPoPs) {
        if ((res = add2AVL(arv, &(cur->leftN), info)) == 1) {
            if (bFactor(cur) >= 2) {
                if (info.idPoPs < (*root)->leftN->info.idPoPs)
                    rotationLL(root);
                else
                    rotationLR(root);
                AVLDisplay(arv->root, stdout);
            }
        }
    } else {
        if (info.idPoPs > cur->info.idPoPs){
            if ((res = add2AVL(arv, &(cur->rightN), info)) == 1){
                if (bFactor(cur) >= 2) {
                    if (info.idPoPs > (*root)->rightN->info.idPoPs)
                        rotationRR(root);
                    else
                        rotationRL(root);
                    AVLDisplay(arv->root, stdout);
                }
            }
        } else {
            return 0;
        }
    }
    cur->nHeight = AVLHeight(cur);

    return res;
}

int removeAVLBranch(AVL arv, BLeaf** node) { // Não atualizado para AVL
    if (arv == NULL)
        return 0;
    if (node == NULL)
        return 1;
    if (*node == NULL)
        return 1;
    removeAVLBranch(arv, &((*node)->leftN));
    removeAVLBranch(arv, &((*node)->rightN));
    free(*node);
    *node = NULL;
    arv->avlSize--;
}


int removeAVLLeaf(BLeaf** node, int value) { //Não atualizado para AVL
	if (*node == NULL){
	    return 0;
	}

    int res;
	if (value < (*node)->info.idPoPs) {
	    if ((res = removeAVLLeaf(&(*node)->leftN, value)) == 1) {
            if (bFactor(*node) >= 2) {
                if (AVLHeight((*node)->rightN->leftN) <= AVLHeight((*node)->rightN->rightN))
                    rotationRR(node);
                else
                    rotationRL(node);
            }
	    }
	}

	if ((*node)->info.idPoPs < value){
	    if ((res = removeAVLLeaf(&(*node)->rightN, value)) == 1) {
            if (bFactor(*node) >= 2) {
                if (AVLHeight((*node)->leftN->rightN) <= AVLHeight((*node)->leftN->leftN))
                    rotationLL(node);
                else
                    rotationLR(node);
            }
	    }
	}

	if ((*node)->info.idPoPs == value) {
	    if (((*node)->leftN == NULL) || ((*node)->rightN == NULL)) { // nó tem 1 filho ou nenhum
			BLeaf* oldNode = (*node);
			if ((*node)->leftN != NULL)
                *node = (*node)->leftN;
            else
                *node = (*node)->rightN;
			free(oldNode);
        } else { // nó tem 2 filhos
			BLeaf* temp = (*node)->rightN;
			while (temp->leftN != NULL)
                temp = temp->leftN;
			(*node)->info = temp->info;
			removeAVLLeaf(&((*node)->rightN), (*node)->info.idPoPs);
            if (bFactor(*node) >= 2){
				if (AVLHeight((*node)->leftN->rightN) <= AVLHeight((*node)->leftN->leftN))
					rotationLL(node);
				else
					rotationLR(node);
			}
		}
		if (*node != NULL)
            (*node)->nHeight = AVLHeight(*node);
		return 1;
	}

	(*node)->nHeight = AVLHeight(*node);
	return res;
}

BLeaf** consultAVL(AVL arv, int idPoPs) {
    if (arv == NULL)
        return NULL;
    BLeaf** cur = &(arv->root);
    while (*cur != NULL) {
        if (idPoPs == (*cur)->info.idPoPs) {
            return cur;
        } else if (idPoPs < (*cur)->info.idPoPs) {
            cur = &((*cur)->leftN);
        } else {
            cur = &((*cur)->rightN);
        }
    }
    return NULL;
}

void AVLDisplay(BLeaf* root, FILE* fp) {
    int height = AVLHeight(root);
    int* seq = AVL2LeveledArray(root);
    int in = 0;
        for (int j = height; j > 0; j--) {
            int iSpace = (j > 1) ? 3*(1 << (j-2)) : 0;
            int space = (iSpace*2) + 4;
            int uS = (iSpace > 0) ? iSpace-3 : 0;
            if (j != height) {
                AVLrePrint(' ', iSpace+uS+2);
                for (int i = 0; i < (1 << (height-j-1)); i++) {
                    (AVLprintValue(seq[in+(i*2)], 0)) ? AVLrePrint('/', 1) : AVLrePrint(' ', 1);
                    AVLrePrint(' ', (space-2) + 2*uS);
                    (AVLprintValue(seq[in+(i*2)+1], 0)) ? AVLrePrint(92, 1) : AVLrePrint(' ', 1);
                        AVLrePrint(' ', 2*(uS+2) + space);
                }
                printf("\n");
            }
            AVLrePrint(' ', iSpace);
            for (int i = (1 << (height-j)); i > 0; i--) {
                (AVLprintValue(seq[in], 0) && AVLprintValue(seq[in*2+1], 0)) ? AVLrePrint('_', uS) : AVLrePrint(' ', uS);
                AVLprintValue(seq[in++], 1);
                (AVLprintValue(seq[in-1], 0) && AVLprintValue(seq[(in-1)*2+2], 0)) ? AVLrePrint('_', uS) : AVLrePrint(' ', uS);
                if (i > 1)
                    AVLrePrint(' ', space);
            }
            printf("\n");
        }
    free(seq);
}

void AVLrePrint(char ch, int q) {
    while (q > 0) {
        printf("%c", ch);
        q--;
    }
}

int AVLprintValue(int value, int mode) {
    if (value != -999) {
        if (mode == 1)
            printf("%02d", value);
        return 1;
    }
    if (mode == 1)
        printf("  ");
    return 0;
}

int* AVL2LeveledArray(BLeaf* root) {
    int maxLeaves = ((1 << AVLHeight(root)) - 1);
    int* seq;
    seq = (int *)malloc(maxLeaves * sizeof(int));
    for (int i = 0; i < maxLeaves; i++)
        seq[i] = -999;
    AVLseekandMap(root, seq, 0);
    return seq;
}

void AVLseekandMap(BLeaf* node,int* seq, int ind) {
    if (node == NULL)
        return;
    seq[ind] = node->info.idPoPs;
    AVLseekandMap (node->leftN, seq, 2*ind+1);
    AVLseekandMap (node->rightN, seq, 2*ind+2);
}

void rotationLL(BLeaf** root) {
    printf("\nRotating LL\n");
    BLeaf* oLeftie;
    oLeftie = (*root)->leftN;
    (*root)->leftN = oLeftie->rightN;
    oLeftie->rightN = (*root);

    (*root)->nHeight = AVLHeight(*root);
    oLeftie->nHeight = AVLHeight(oLeftie);

    (*root) = oLeftie;
}

void rotationRR(BLeaf** root) {
    printf("\nRotating RR\n");
    BLeaf* oRightie;
    oRightie = (*root)->rightN;
    (*root)->rightN = oRightie->leftN;
    oRightie->leftN = (*root);

    (*root)->nHeight = AVLHeight(*root);
    oRightie->nHeight = AVLHeight(oRightie);

    (*root) = oRightie;
}

void rotationLR(BLeaf** root) {
    rotationRR(&((*root)->leftN));
    rotationLL(root);
}

void rotationRL(BLeaf** root) {
    rotationLL(&((*root)->rightN));
    rotationRR(root);
}