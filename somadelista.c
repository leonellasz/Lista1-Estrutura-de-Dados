#include <stdio.h>


int soma(int arr[], int n) {
    
    if (n <= 0) {
        return 0;
    }
    
    
    return arr[0] + soma(arr + 1, n - 1);
}

int main() {
    
    int lista_soma[] = {1, 2, 3, 4};
    int tamanho = sizeof(lista_soma) / sizeof(lista_soma[0]);

    printf("A soma da lista [1, 2, 3, 4] eh: %d\n", soma(lista_soma, tamanho));

    return 0;
}