#include <stdio.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

No *unirListas(No *primeira, No *segunda)
{
    if (primeira == NULL) {
        return segunda;
    }

    No *ultimo = primeira;
    while (ultimo->proximo != NULL) {
        ultimo = ultimo->proximo;
    }
    /* O último nó da primeira passa a apontar para o primeiro nó da segunda. */
    ultimo->proximo = segunda;
    return primeira;
}

void exibirLista(const No *atual)
{
    while (atual != NULL) {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }
    puts("NULL");
}

int main(void)
{
    No c = {30, NULL};
    No b = {20, &c};
    No a = {10, &b};

    No f = {60, NULL};
    No e = {50, &f};
    No d = {40, &e};

    printf("Lista 1: ");
    exibirLista(&a);
    printf("Lista 2: ");
    exibirLista(&d);

    No *unida = unirListas(&a, &d);
    printf("Resultado: ");
    exibirLista(unida);
    return 0;
}
