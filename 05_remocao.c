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

void removerInicio(No **inicio)
{
    if (*inicio == NULL) {
        return;
    }
    No *removido = *inicio;
    *inicio = removido->proximo;
    free(removido);
}

void removerFinal(No **inicio)
{
    if (*inicio == NULL) {
        return;
    }
    if ((*inicio)->proximo == NULL) {
        removerInicio(inicio);
        return;
    }

    No *penultimo = *inicio;
    while (penultimo->proximo->proximo != NULL) {
        penultimo = penultimo->proximo;
    }
    free(penultimo->proximo);
    penultimo->proximo = NULL;
}

void removerValor(No **inicio, int valor)
{
    No *atual = *inicio;
    No *anterior = NULL;
    while (atual != NULL && atual->dado != valor) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        printf("Valor %d não encontrado.\n", valor);
        return;
    }

    if (anterior == NULL) {
        *inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }
    free(atual);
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
    No *inicio = NULL;
    for (int valor = 50; valor >= 10; valor -= 10) {
        if (!inserirInicio(&inicio, valor)) {
            while (inicio != NULL) {
                removerInicio(&inicio);
            }
            return 1;
        }
    }

    printf("Lista inicial: ");
    exibirLista(inicio);
    removerInicio(&inicio);
    printf("Após remover o primeiro: ");
    exibirLista(inicio);
    removerFinal(&inicio);
    printf("Após remover o último: ");
    exibirLista(inicio);
    removerValor(&inicio, 30);
    printf("Após remover 30: ");
    exibirLista(inicio);

    while (inicio != NULL) {
        removerInicio(&inicio);
        printf("Após remover o primeiro: ");
        exibirLista(inicio);
    }
    return 0;
}
