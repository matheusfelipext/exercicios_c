#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

int inserirInicio(No **inicio, int valor)
{
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        puts("Memória insuficiente.");
        return 0;
    }

    novo->dado = valor;
    novo->proximo = *inicio;
    *inicio = novo;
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

int main(void)
{
    No *inicio = NULL;
    for (int valor = 10; valor <= 30; valor += 10) {
        if (!inserirInicio(&inicio, valor)) {
            liberarLista(inicio);
            return 1;
        }
        printf("Após inserir %d: ", valor);
        exibirLista(inicio);
    }

    liberarLista(inicio);
    return 0;
}
