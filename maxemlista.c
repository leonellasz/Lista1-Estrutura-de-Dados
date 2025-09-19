#include <stdio.h>


int max(int a, int b) {
    return (a > b) ? a : b;
}

int maximo(int arr[], int n) {
    
    if (n == 1) {
        return arr[0];
    }
    
   
    int max_do_resto = maximo(arr + 1, n - 1);
    
   
    return max(arr[0], max_do_resto);
}

int main() {

    int lista_numeros[] = {3, 7, 2, 9, 1};
    int tamanho = sizeof(lista_numeros) / sizeof(lista_numeros[0]);
    
    printf("O maior elemento na lista [3, 7, 2, 9, 1] eh: %d\n", maximo(lista_numeros, tamanho)); 
    
    return 0;
}