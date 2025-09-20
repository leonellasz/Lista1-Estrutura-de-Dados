
#include <stdio.h>
#include <stdlib.h>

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


void pre_ordem(Node* raiz) {
    if (!raiz) return;
    printf("%d ", raiz->valor);
    pre_ordem(raiz->esquerdo);
    pre_ordem(raiz->direito);
}


void em_ordem(Node* raiz) {
    if (!raiz) return;
    em_ordem(raiz->esquerdo);
    printf("%d ", raiz->valor);
    em_ordem(raiz->direito);
}


void pos_ordem(Node* raiz) {
    if (!raiz) return;
    pos_ordem(raiz->esquerdo);
    pos_ordem(raiz->direito);
    printf("%d ", raiz->valor);
}


int main(void) {
    Node* raiz = NULL;
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; ++i) raiz = inserir(raiz, vals[i]);

    printf("Pre-ordem: ");
    pre_ordem(raiz);
    printf("\n");

    printf("Em-ordem: ");
    em_ordem(raiz);
    printf("\n");

    printf("Pos-ordem: ");
    pos_ordem(raiz);
    printf("\n");

    return 0;
}
