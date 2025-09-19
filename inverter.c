#include <stdio.h>
#include <string.h>

void inverter(char texto[]) {
    int tamanho = strlen(texto);

    if (tamanho <= 1) {
        return; 
    }

    char primeiro = texto[0];
    char ultimo = texto[tamanho - 1];

    texto[0] = ultimo;
    texto[tamanho - 1] = '\0';     

    inverter(texto + 1);             

    texto[tamanho - 1] = primeiro;   
}

int main() {
    char palavra[] = "recursao";

    inverter(palavra);

    printf("%s\n", palavra);

    return 0;
}
