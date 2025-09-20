#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int valor;
    struct Node *esq;
    struct Node *dir;
    int altura;
} Node;

int altura(Node* n) {
    return (n == NULL) ? 0 : n->altura;
}

int max(int a, int b) { return (a > b) ? a : b; }

Node* novoNo(int valor) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->valor = valor;
    n->esq = n->dir = NULL;
    n->altura = 1; 
    return n;
}

int fator_balanceamento(Node* n) {
    if (!n) return 0;
    return altura(n->esq) - altura(n->dir);
}

Node* rotacao_direita(Node* y) {
    Node* x = y->esq;
    Node* T2 = x->dir;

    // rotação
    x->dir = y;
    y->esq = T2;

    // atualizar alturas
    y->altura = max(altura(y->esq), altura(y->dir)) + 1;
    x->altura = max(altura(x->esq), altura(x->dir)) + 1;

    printf("Rotacao direita em %d -> novo topo %d\n", y->valor, x->valor);

    return x; 
}

Node* rotacao_esquerda(Node* x) {
    Node* y = x->dir;
    Node* T2 = y->esq;

    // rotação
    y->esq = x;
    x->dir = T2;

    // atualizar alturas
    x->altura = max(altura(x->esq), altura(x->dir)) + 1;
    y->altura = max(altura(y->esq), altura(y->dir)) + 1;

    printf("Rotacao esquerda em %d -> novo topo %d\n", x->valor, y->valor);

    return y;
}

Node* inserir_avl(Node* no, int valor) {
    if (no == NULL) return novoNo(valor);

    if (valor < no->valor)
        no->esq = inserir_avl(no->esq, valor);
    else if (valor > no->valor)
        no->dir = inserir_avl(no->dir, valor);
    else
        return no; 

    no->altura = 1 + max(altura(no->esq), altura(no->dir));
    int fb = fator_balanceamento(no);

    // Caso LL
    if (fb > 1 && valor < no->esq->valor)
        return rotacao_direita(no);

    // Caso RR
    if (fb < -1 && valor > no->dir->valor)
        return rotacao_esquerda(no);

    // Caso LR
    if (fb > 1 && valor > no->esq->valor) {
        printf("Caso LR detectado em %d\n", no->valor);
        no->esq = rotacao_esquerda(no->esq);
        return rotacao_direita(no);
    }

    // Caso RL
    if (fb < -1 && valor < no->dir->valor) {
        printf("Caso RL detectado em %d\n", no->valor);
        no->dir = rotacao_direita(no->dir);
        return rotacao_esquerda(no);
    }

    return no;
}

bool esta_balanceada(Node* raiz) {
    if (raiz == NULL) return true;
    int fb = fator_balanceamento(raiz);
    if (fb < -1 || fb > 1) return false;
    return esta_balanceada(raiz->esq) && esta_balanceada(raiz->dir);
}

void em_ordem(Node* r) {
    if (!r) return;
    em_ordem(r->esq);
    printf("%d ", r->valor);
    em_ordem(r->dir);
}

/* ====== Impressão da árvore no terminal ====== */
#define COUNT 5  // espaçamento horizontal

void print2D(Node* root, int space) {
    if (root == NULL)
        return;

    space += COUNT;

    // imprime subárvore da direita primeiro
    print2D(root->dir, space);

    // imprime valor do nó
    printf("\n");
    for (int i = COUNT; i < space; i++)
        printf(" ");
    printf("%d\n", root->valor);

    // imprime subárvore da esquerda
    print2D(root->esq, space);
}

void printTree(Node* root) {
    print2D(root, 0);
}
/* ============================================ */

int main(void) {
    Node* raiz = NULL;
    int vals[] = {10, 20, 30, 40, 50, 25};

    for (int i = 0; i < (int)(sizeof(vals)/sizeof(vals[0])); ++i) {
        printf("\n-- Inserindo %d --\n", vals[i]);
        raiz = inserir_avl(raiz, vals[i]);

        // imprime a árvore a cada inserção
        printTree(raiz);
        printf("\n");
    }

    printf("\nEm-ordem da AVL final: ");
    em_ordem(raiz);
    printf("\n");

    printf("Arvore esta balanceada? %s\n", esta_balanceada(raiz) ? "Sim" : "Nao");

    return 0;
}
