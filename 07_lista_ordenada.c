#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

int inserirOrdenado(No **inicio, int valor)
{
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        puts("Memória insuficiente.");
        return 0;
    }
    novo->dado = valor;

    No *anterior = NULL;
    No *atual = *inicio;
    while (atual != NULL && atual->dado < valor) {
        anterior = atual;
        atual = atual->proximo;
    }

    /* O novo nó fica entre anterior e atual. */
    novo->proximo = atual;
    if (anterior == NULL) {
        *inicio = novo;
    } else {
        anterior->proximo = novo;
    }
    return 1;
}

void exibirLista(const No *atual)
{
    while (atual != NULL) {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }
    puts("NULL");
}

void liberarLista(No *inicio)
{
    while (inicio != NULL) {
        No *proximo = inicio->proximo;
        free(inicio);
        inicio = proximo;
    }
}

void inserirEMostrar(No **inicio, int valor)
{
    if (inserirOrdenado(inicio, valor)) {
        printf("Após inserir %d: ", valor);
        exibirLista(*inicio);
    }
}

int main(void)
{
    No *inicio = NULL;
    inserirEMostrar(&inicio, 30);
    inserirEMostrar(&inicio, 10);
    inserirEMostrar(&inicio, 40);
    inserirEMostrar(&inicio, 20);
    inserirEMostrar(&inicio, 20);
    liberarLista(inicio);
    return 0;
}
