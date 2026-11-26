/* Exercício 1
   dado guarda o número inteiro deste nó.
   proximo guarda o endereço do nó seguinte. NULL indica o fim da lista.
   O tipo é struct No * porque o próximo elemento tem a mesma estrutura.
   Dentro da definição, o nome struct No já existe e o apelido No só
   fica disponível depois da chave de fechamento.
*/
#include <stdio.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

int main(void)
{
    No segundo = {20, NULL};
    No primeiro = {10, &segundo};

    printf("Dado do primeiro nó: %d\n", primeiro.dado);
    printf("Dado do nó seguinte: %d\n", primeiro.proximo->dado);
    return 0;
}
