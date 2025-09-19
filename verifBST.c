#include <stdio.h>
#include <stdlib.h> 
#include <stdbool.h> 
#include <limits.h> 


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


bool _ehBstRecursivo(Node* no, long min_val, long max_val) {
  
    if (no == NULL) {
        return true;
    }
    
    
    if (no->valor <= min_val || no->valor >= max_val) {
        return false;
    }
    
  
    return _ehBstRecursivo(no->esquerda, min_val, no->valor) &&
           _ehBstRecursivo(no->direita, no->valor, max_val);
}


bool ehBst(Node* raiz) {
   
    return _ehBstRecursivo(raiz, LONG_MIN, LONG_MAX);
}

int main() {

    
    Node* raiz_valida = NULL;
    raiz_valida = inserir(raiz_valida, 50);
    raiz_valida = inserir(raiz_valida, 30);
    raiz_valida = inserir(raiz_valida, 70);
    printf("A arvore valida eh uma BST? %s\n", ehBst(raiz_valida) ? "Sim" : "Nao");

    
    Node* raiz_invalida = criarNo(50);
    raiz_invalida->esquerda = criarNo(30);
    
    raiz_invalida->esquerda->direita = criarNo(60); 
    printf("A arvore invalida eh uma BST? %s\n", ehBst(raiz_invalida) ? "Sim" : "Nao");

    liberarArvore(raiz_valida);
    liberarArvore(raiz_invalida);
    return 0;
}