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
    if (raiz == NULL) return criarNo(valor);
    if (valor < raiz->valor)
        raiz->esquerda = inserir(raiz->esquerda, valor);
    else if (valor > raiz->valor)
        raiz->direita = inserir(raiz->direita, valor);
    return raiz;
}

void liberarArvore(Node* raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    free(raiz);
}

bool buscar(Node* raiz, int valor) {
  
    if (raiz == NULL) {
        return false;
    }

    if (raiz->valor == valor) {
        return true;
    }
    
  
    if (valor < raiz->valor) {
        return buscar(raiz->esquerda, valor);
    } else {
        return buscar(raiz->direita, valor);
    }
}

int main() {

    Node* raiz = NULL;
    int valores[] = {50, 30, 70, 20, 40};
    int n = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < n; i++) {
        raiz = inserir(raiz, valores[i]);
    }

    printf("Buscando pelo valor 40: %s\n", buscar(raiz, 40) ? "Encontrado (True)" : "Nao Encontrado (False)");
    printf("Buscando pelo valor 99: %s\n", buscar(raiz, 99) ? "Encontrado (True)" : "Nao Encontrado (False)");

    liberarArvore(raiz);
    return 0;
}