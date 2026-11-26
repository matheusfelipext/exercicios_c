#include <stdio.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

/* A primeira posição é 1. O retorno é o endereço do primeiro nó com o valor. */
No *buscar(No *atual, int valor, int *posicao)
{
    *posicao = 1;
    while (atual != NULL) {
        if (atual->dado == valor) {
            return atual;
        }
        atual = atual->proximo;
        (*posicao)++;
    }
    *posicao = 0;
    return NULL;
}

void mostrarBusca(No *inicio, int valor)
{
    int posicao;
    No *encontrado = buscar(inicio, valor, &posicao);
    if (encontrado == NULL) {
        printf("%d não foi encontrado.\n", valor);
    } else {
        printf("%d está na posição %d. Endereço: %p\n",
               valor, posicao, (void *)encontrado);
    }
}

int main(void)
{
    No terceiro = {30, NULL};
    No segundo = {20, &terceiro};
    No primeiro = {10, &segundo};

    puts("Lista: 10 -> 20 -> 30 -> NULL");
    mostrarBusca(&primeiro, 20);
    mostrarBusca(&primeiro, 99);
    return 0;
}
