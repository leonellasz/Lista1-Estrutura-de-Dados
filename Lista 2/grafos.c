#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_VERTICES 6

const char nomes[] = {'A', 'B', 'C', 'D', 'E', 'F'};

int grafo[NUM_VERTICES][NUM_VERTICES] = {0};

void adicionarAresta(int u, int v) {
    grafo[u][v] = 1;
    grafo[v][u] = 1; 
}

void imprimirMatriz() {
    printf("a) Matriz de Adjacencia:\n  ");
    for (int i = 0; i < NUM_VERTICES; i++) printf("%c ", nomes[i]);
    printf("\n");
    for (int i = 0; i < NUM_VERTICES; i++) {
        printf("%c ", nomes[i]);
        for (int j = 0; j < NUM_VERTICES; j++) {
            printf("%d ", grafo[i][j]);
        }
        printf("\n");
    }
}


void bfs(int inicio) {
    printf("\nb) Busca em Largura (BFS) iniciando em %c:\n", nomes[inicio]);
    bool visitado[NUM_VERTICES] = {false};
    int fila[NUM_VERTICES];
    int frente = 0, tras = 0;

    visitado[inicio] = true;
    fila[tras++] = inicio;

    while (frente != tras) {
        int u = fila[frente++];
        printf("%c ", nomes[u]);


        for (int v = 0; v < NUM_VERTICES; v++) {
            if (grafo[u][v] && !visitado[v]) {
                visitado[v] = true;
                fila[tras++] = v;
            }
        }
    }
    printf("\n");
}


void dfs_recursivo(int u, bool visitado[]) {
    visitado[u] = true;
    printf("%c ", nomes[u]);


    for (int v = 0; v < NUM_VERTICES; v++) {
        if (grafo[u][v] && !visitado[v]) {
            dfs_recursivo(v, visitado);
        }
    }
}

void dfs(int inicio) {
    printf("\nc) Busca em Profundidade (DFS) iniciando em %c:\n", nomes[inicio]);
    bool visitado[NUM_VERTICES] = {false};
    dfs_recursivo(inicio, visitado);
    printf("\n");
}


int main() {

 
    adicionarAresta(0, 1); // A-B
    adicionarAresta(0, 2); // A-C
    adicionarAresta(1, 3); // B-D
    adicionarAresta(1, 4); // B-E
    adicionarAresta(2, 5); // C-F
    adicionarAresta(4, 5); // E-F
 
    imprimirMatriz();
    bfs(0); 
    dfs(0); 

    return 0;
}