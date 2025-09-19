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


int contarNos(Node* raiz) {
   
    if (raiz == NULL) {
        return 0;
    }
   
    return 1 + contarNos(raiz->esquerda) + contarNos(raiz->direita);
}


int contarFolhas(Node* raiz) {

    if (raiz == NULL) {
        return 0;
    }
   
    if (raiz->esquerda == NULL && raiz->direita == NULL) {
        return 1;
    }
  
    return contarFolhas(raiz->esquerda) + contarFolhas(raiz->direita);
}

int main() {

    Node* raiz = NULL;
    int nos[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(nos) / sizeof(nos[0]);
    for(int i=0; i<n; i++) raiz = inserir(raiz, nos[i]);

    printf("Numero total de nos: %d\n", contarNos(raiz));
    printf("Numero de nos folha: %d\n", contarFolhas(raiz));
    
    liberarArvore(raiz);
    return 0;
}