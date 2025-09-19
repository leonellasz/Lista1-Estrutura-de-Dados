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


bool busca(Node* raiz, int valor) {
   
    if (raiz == NULL) {
        return false;
    }
   
    if (raiz->valor == valor) {
        return true;
    }
    
   
    if (valor < raiz->valor) {
        return busca(raiz->esquerda, valor);
    } 
    
    else {
        return busca(raiz->direita, valor);
    }
}

int main() {
   
    Node* raiz = NULL;
    int nos[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(nos) / sizeof(nos[0]);
    for(int i=0; i<n; i++) raiz = inserir(raiz, nos[i]);

    printf("O valor 40 esta na arvore? %s\n", busca(raiz, 40) ? "Sim" : "Nao");
    printf("O valor 99 esta na arvore? %s\n", busca(raiz, 99) ? "Sim" : "Nao");
    
    liberarArvore(raiz);
    return 0;
}