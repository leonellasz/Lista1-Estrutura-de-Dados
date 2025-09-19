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


void liberarArvore(Node* raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    free(raiz);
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


void in_ordem(Node* raiz) {
    if (raiz != NULL) {
        in_ordem(raiz->esquerda);
        printf("%d ", raiz->valor);
        in_ordem(raiz->direita);
    }
}


int main() {
    Node* raiz = NULL;
    
    raiz = inserir(raiz, 50);
    raiz = inserir(raiz, 30);
    raiz = inserir(raiz, 70);
    raiz = inserir(raiz, 20);
    raiz = inserir(raiz, 40);
    
    printf("Arvore construida. Percurso em ordem (deve mostrar os numeros ordenados):\n");
    in_ordem(raiz);
    printf("\n");
    
 
    liberarArvore(raiz);
    
    return 0;
}