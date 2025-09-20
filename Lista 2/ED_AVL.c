#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


typedef struct Node {
    int valor;
    struct Node* esquerda;
    struct Node* direita;
    int altura;
} Node;


int max(int a, int b) { return (a > b) ? a : b; }
int altura(Node* no) { return (no == NULL) ? -1 : no->altura; }
Node* criarNo(int valor) {
    Node* no = (Node*)malloc(sizeof(Node));
    no->valor = valor;
    no->esquerda = NULL;
    no->direita = NULL;
    no->altura = 0;
    return no;
}

int fator_balanceamento(Node* no) { 
    if (no == NULL) return 0;
    return altura(no->esquerda) - altura(no->direita);
}

Node* rotacao_direita(Node* y) { 
    Node* x = y->esquerda;
    Node* T2 = x->direita;
    x->direita = y;
    y->esquerda = T2;
    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;
    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;
    return x;
}

Node* rotacao_esquerda(Node* x) { 
    Node* y = x->direita;
    Node* T2 = y->esquerda;
    y->esquerda = x;
    x->direita = T2;
    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;
    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;
    return y;
}


Node* inserir_avl(Node* no, int valor) {
    if (no == NULL) return criarNo(valor);
    if (valor < no->valor) no->esquerda = inserir_avl(no->esquerda, valor);
    else if (valor > no->valor) no->direita = inserir_avl(no->direita, valor);
    else return no;

    no->altura = 1 + max(altura(no->esquerda), altura(no->direita));
    int fb = fator_balanceamento(no);

    if (fb > 1 && valor < no->esquerda->valor) return rotacao_direita(no);
    if (fb < -1 && valor > no->direita->valor) return rotacao_esquerda(no);
    if (fb > 1 && valor > no->esquerda->valor) {
        no->esquerda = rotacao_esquerda(no->esquerda);
        return rotacao_direita(no);
    }
    if (fb < -1 && valor < no->direita->valor) {
        no->direita = rotacao_direita(no->direita);
        return rotacao_esquerda(no);
    }
    return no;
}


void _verificacao_recursiva(Node* no, bool* resultado) {
    if (no == NULL || !(*resultado)) return;
    int fb = fator_balanceamento(no);
    if (fb < -1 || fb > 1) *resultado = false;
    _verificacao_recursiva(no->esquerda, resultado);
    _verificacao_recursiva(no->direita, resultado);
}

bool verificacao_balanceada(Node* raiz) {
    bool res = true;
    _verificacao_recursiva(raiz, &res);
    return res;
}


int main() {
   
    Node* raiz = NULL;
    int valores[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(valores)/sizeof(valores[0]);

    for(int i=0; i < n; i++) {
        raiz = inserir_avl(raiz, valores[i]);
    }
    printf("Arvore AVL construida com os valores do Exercicio 3.\n");
    printf("A arvore esta balanceada? %s\n", verificacao_balanceada(raiz) ? "Sim" : "Nao");
    

    return 0;
}