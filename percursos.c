#include <stdio.h>
#include <stdlib.h> 
#include <stdbool.h> 


typedef struct Node {
    int valor;
    struct Node* esquerda;
    struct Node* direita;
} Node;


Node* criarNo(int valor) {
    Node* novoNo = (Node*)malloc(sizeof(Node));
    novoNo->valor = valor;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}


Node* inserir(Node* raiz, int valor) {
    if (raiz == NULL) {
        return criarNo(valor);
    }
    
    if (valor < raiz->valor) {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    } else if (valor > raiz->valor) {
        raiz->direita = inserir(raiz->direita, valor);
    }
    
    return raiz; 
}

void liberarArvore(Node* raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    free(raiz);
}


void pre_ordem(Node* raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->valor); 
        pre_ordem(raiz->esquerda);  
        pre_ordem(raiz->direita);   
    }
}


void in_ordem(Node* raiz) {
    if (raiz != NULL) {
        in_ordem(raiz->esquerda);  
        printf("%d ", raiz->valor); 
        in_ordem(raiz->direita);   
    }
}


void pos_ordem(Node* raiz) {
    if (raiz != NULL) {
        pos_ordem(raiz->esquerda);  
        pos_ordem(raiz->direita);   
        printf("%d ", raiz->valor); 
    }
}

int main() {
    Node* raiz = NULL;
    int nos[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(nos) / sizeof(nos[0]);
    for(int i=0; i<n; i++) raiz = inserir(raiz, nos[i]);

    printf("Pre-ordem: "); pre_ordem(raiz); printf("\n");
    printf("In-ordem:  "); in_ordem(raiz);  printf("\n");
    printf("Pos-ordem: "); pos_ordem(raiz); printf("\n");
    
    liberarArvore(raiz);
    return 0;
}