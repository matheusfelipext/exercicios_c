#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

int inserirFinal(No **inicio, int valor)
{
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        puts("Memória insuficiente.");
        return 0;
    }

    novo->dado = valor;
    novo->proximo = NULL;
    if (*inicio == NULL) {
        *inicio = novo;
    } else {
        No *ultimo = *inicio;
        while (ultimo->proximo != NULL) {
            ultimo = ultimo->proximo;
        }
        ultimo->proximo = novo;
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

int main(void)
{
    No *inicio = NULL;
    for (int valor = 10; valor <= 30; valor += 10) {
        if (!inserirFinal(&inicio, valor)) {
            liberarLista(inicio);
            return 1;
        }
        printf("Após inserir %d: ", valor);
        exibirLista(inicio);
    }

    puts("Com apenas o ponteiro de início, a inserção no final percorre a lista");
    puts("até o último nó. Na inserção no início, basta ligar o novo nó ao primeiro.");
    liberarLista(inicio);
    return 0;
}
