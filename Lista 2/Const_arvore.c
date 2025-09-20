#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

Node* menorValorNo(Node* no) {
    Node* atual = no;
    while (atual && atual->esquerda != NULL)
        atual = atual->esquerda;
    return atual;
}

Node* remover(Node* raiz, int valor) {
    if (raiz == NULL) return raiz;

    if (valor < raiz->valor)
        raiz->esquerda = remover(raiz->esquerda, valor);
    else if (valor > raiz->valor)
        raiz->direita = remover(raiz->direita, valor);
    else {
        if (raiz->esquerda == NULL) {
            Node* temp = raiz->direita;
            free(raiz);
            return temp;
        } else if (raiz->direita == NULL) {
            Node* temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        Node* temp = menorValorNo(raiz->direita);
        raiz->valor = temp->valor;
        raiz->direita = remover(raiz->direita, temp->valor);
    }
    return raiz;
}

int altura(Node* raiz) {
    if (raiz == NULL) return 0;
    int esq = altura(raiz->esquerda);
    int dir = altura(raiz->direita);
    return (esq > dir ? esq : dir) + 1;
}

void imprimirNivel(Node** nos, int numNos, int espacoEntre) {
    for (int i = 0; i < numNos; i++) {
        if (nos[i] != NULL)
            printf("%*2d%*s", espacoEntre, nos[i]->valor, espacoEntre, "");
        else
            printf("%*s%*s", espacoEntre, "", espacoEntre, "");
    }
    printf("\n");
}

void imprimirLigacoes(Node** nos, int numNos, int espacoEntre) {
    for (int i = 0; i < numNos; i++) {
        if (nos[i] != NULL) {
            if (nos[i]->esquerda != NULL)
                printf("%*s", espacoEntre, "/");
            else
                printf("%*s", espacoEntre, "");
            if (nos[i]->direita != NULL)
                printf("%*s", espacoEntre, "\\");
            else
                printf("%*s", espacoEntre, "");
        } else {
            printf("%*s%*s", espacoEntre, "", espacoEntre, "");
        }
    }
    printf("\n");
}

void desenharArvore(Node* raiz) {
    if (raiz == NULL) return;

    int h = altura(raiz);
    int maxNos = pow(2, h) - 1;
    int espacoBase = 4; // aumentei o espaçamento

    Node** fila = (Node**)malloc(maxNos * sizeof(Node*));
    int inicio = 0, fim = 0;

    fila[fim++] = raiz;

    for (int nivel = 1; nivel <= h; nivel++) {
        int numNos = pow(2, nivel - 1);
        int espacoEntre = (maxNos / numNos) * espacoBase;

        imprimirNivel(fila + inicio, numNos, espacoEntre);
        if (nivel < h)
            imprimirLigacoes(fila + inicio, numNos, espacoEntre / 2);

        for (int i = 0; i < numNos; i++) {
            Node* atual = fila[inicio++];
            if (atual != NULL) {
                fila[fim++] = atual->esquerda;
                fila[fim++] = atual->direita;
            } else {
                fila[fim++] = NULL;
                fila[fim++] = NULL;
            }
        }
    }

    free(fila);
}

int main() {
    Node* raiz = NULL;
    int valores[] = {45, 20, 60, 15, 25, 50, 70, 65, 80};
    int n = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < n; i++) {
        raiz = inserir(raiz, valores[i]);
    }

    printf("Arvore apos insercao:\n");
    desenharArvore(raiz);

    raiz = remover(raiz, 60);

    printf("\nArvore apos remocao do no 60:\n");
    desenharArvore(raiz);

    return 0;
}
