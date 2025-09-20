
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


int main(void) {
    Node* raiz = NULL;
    raiz = inserir(raiz, 50);
    raiz = inserir(raiz, 30);
    raiz = inserir(raiz, 70);

    printf("Raiz: %d\n", raiz->valor);
    printf("Filho esquerdo da raiz: %d\n", raiz->esquerdo->valor);
    printf("Filho direito da raiz: %d\n", raiz->direito->valor);

    return 0;
}
