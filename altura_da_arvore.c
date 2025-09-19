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


int max(int a, int b) {
    return (a > b) ? a : b;
}


int altura(Node* raiz) {
 
    if (raiz == NULL) {
        return -1;
    }
    
    int altura_esq = altura(raiz->esquerda);
    int altura_dir = altura(raiz->direita);
    
   
    return 1 + max(altura_esq, altura_dir);
}

int main() {

    Node* raiz = NULL;
    int nos[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(nos) / sizeof(nos[0]);
    for(int i=0; i<n; i++) raiz = inserir(raiz, nos[i]);

    printf("A altura da arvore eh: %d\n", altura(raiz));
    
    liberarArvore(raiz);
    return 0;
}