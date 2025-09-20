
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int valor;
    struct Node *esquerdo;
    struct Node *direito;
} Node;

Node* novo_no(int valor) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->valor = valor;
    n->esquerdo = n->direito = NULL;
    return n;
}

Node* inserir(Node* raiz, int valor) {
    if (raiz == NULL) return novo_no(valor);
    if (valor < raiz->valor)
        raiz->esquerdo = inserir(raiz->esquerdo, valor);
    else if (valor > raiz->valor)
        raiz->direito = inserir(raiz->direito, valor);
    return raiz;
}


bool buscar(Node* raiz, int valor) {
    if (raiz == NULL) return false;
    if (valor == raiz->valor) return true;
    if (valor < raiz->valor) return buscar(raiz->esquerdo, valor);
    return buscar(raiz->direito, valor);
}


int main(void) {
    Node* raiz = NULL;
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; ++i) raiz = inserir(raiz, vals[i]);

    printf("Buscar 60: %s\n", buscar(raiz, 60) ? "Encontrado" : "Nao encontrado");
    printf("Buscar 25: %s\n", buscar(raiz, 25) ? "Encontrado" : "Nao encontrado");
    return 0;
}
