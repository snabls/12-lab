#include <stdio.h>
#include <stdlib.h>

typedef struct node *bst;

struct node { 
    int elem; 
    bst left, right; 
};

bst bst_create(void) { 
    return NULL; 
}

int bst_insert(bst *T, int elem) {
    if (T == NULL) return 1;
    if (*T == NULL) {
        *T = malloc(sizeof **T);
        if (*T == NULL) return 1;
        (*T)->elem = elem;
        (*T)->left = (*T)->right = NULL;
        return 0;
    }
    if (elem == (*T)->elem) return 1;
    if (elem < (*T)->elem) return bst_insert(&(*T)->left, elem);
    return bst_insert(&(*T)->right, elem);
}
int bst_search(bst T, int elem) {
    while (T != NULL && T->elem != elem)
        T = elem < T->elem ? T->left : T->right;
    return T != NULL;
}
void bst_inorder(bst T) {
    if (T != NULL) {
        bst_inorder(T->left);
        printf("%d ", T->elem);
        bst_inorder(T->right);
    }
}
void bst_destroy(bst *T) {
    if (T != NULL && *T != NULL) {
        bst_destroy(&(*T)->left);
        bst_destroy(&(*T)->right);
        free(*T);
        *T = NULL;
    }
}
/* Funzioni richieste */
int bst_count(bst T) {
    if(T == NULL){
        return 0;
    }
    return 1 + bst_count(T->left) + bst_count(T->right);
}
int bst_count_leaves(bst T) {
    if(T == NULL){
        return 0;
    }

    if(T->left == NULL && T->right==NULL){
        return 1;
    }
    return bst_count_leaves(T->left) + bst_count_leaves(T->right);
}
int main(void) {
    int values[] = {8,3,12,1,6,10,14,4,7};
    int i;
    bst T = bst_create();
    for (i = 0; i < 9; i++) {
        if (bst_insert(&T, values[i]) != 0) { bst_destroy(&T); return 1; }
    }
    printf("Elementi dell'albero: "); bst_inorder(T);
    printf("\nNumero di nodi: %d\nNumero di foglie: %d\n", bst_count(T), bst_count_leaves(T));
    bst_destroy(&T);
    return 0;
}
