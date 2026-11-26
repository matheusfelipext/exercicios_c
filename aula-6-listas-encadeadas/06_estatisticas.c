#include <stdio.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

typedef struct Estatisticas
{
    int quantidade;
    int maior;
    int menor;
    long long soma;
    double media;
} Estatisticas;

Estatisticas calcularEstatisticas(const No *atual)
{
    Estatisticas resultado = {0};
    if (atual == NULL) {
        return resultado;
    }

    /* Começar pelo primeiro valor também funciona quando todos são negativos. */
    resultado.menor = atual->dado;
    resultado.maior = atual->dado;
    while (atual != NULL) {
        int valor = atual->dado;
        resultado.quantidade++;
        resultado.soma += valor;
        if (valor < resultado.menor) {
            resultado.menor = valor;
        }
        if (valor > resultado.maior) {
            resultado.maior = valor;
        }
        atual = atual->proximo;
    }
    resultado.media = (double)resultado.soma / resultado.quantidade;
    return resultado;
}

void mostrarEstatisticas(Estatisticas resultado)
{
    printf("Quantidade: %d\nSoma: %lld\n", resultado.quantidade, resultado.soma);
    if (resultado.quantidade == 0) {
        puts("A lista vazia não possui maior, menor ou média.");
        return;
    }
    printf("Maior: %d\nMenor: %d\nMédia: %.2f\n",
           resultado.maior, resultado.menor, resultado.media);
}

int main(void)
{
    No quarto = {2, NULL};
    No terceiro = {5, &quarto};
    No segundo = {-3, &terceiro};
    No primeiro = {10, &segundo};

    puts("Lista: 10 -> -3 -> 5 -> 2 -> NULL");
    mostrarEstatisticas(calcularEstatisticas(&primeiro));
    puts("\nLista vazia");
    mostrarEstatisticas(calcularEstatisticas(NULL));
    return 0;
}
