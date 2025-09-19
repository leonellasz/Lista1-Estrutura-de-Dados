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


Node* menorElemento(Node* no) {
    if (no == NULL) return NULL;
    Node* atual = no;
    
    while (atual->esquerda != NULL) {
        atual = atual->esquerda;
    }
    return atual;
}


Node* maiorElemento(Node* no) {
    if (no == NULL) return NULL;
    Node* atual = no;
    
    while (atual->direita != NULL) {
        atual = atual->direita;
    }
    return atual;
}

int main() {
    
    Node* raiz = NULL;
    int nos[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(nos) / sizeof(nos[0]);
    for(int i=0; i<n; i++) raiz = inserir(raiz, nos[i]);

    Node* menor = menorElemento(raiz);
    Node* maior = maiorElemento(raiz);
    
    if (menor) printf("Menor elemento: %d\n", menor->valor);
    if (maior) printf("Maior elemento: %d\n", maior->valor);
    
    liberarArvore(raiz);
    return 0;
}