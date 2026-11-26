/* Fontes da pesquisa
   Universidade de Michigan, "Lists"
   https://eecs.umich.edu/courses/eecs380/ALG/lists.html
   Universidade da Califórnia em Irvine, "Linked List Variations"
   https://ics.uci.edu/~thornton/ics46/Notes/LinkedLists/
*/
#include <stdio.h>

int main(void)
{
    puts("Lista simplesmente encadeada");
    puts("Cada nó aponta para o próximo. Na versão linear, o último aponta para NULL.");
    puts("Vantagem: um ponteiro por nó é suficiente para percorrer a lista.");
    puts("Desvantagem: para achar o anterior, é preciso procurá-lo desde o início.");
    puts("Exemplo: uma pilha de pratos, com inserção e retirada pelo topo.");

    puts("\nLista duplamente encadeada");
    puts("Cada nó aponta para o anterior e para o próximo.");
    puts("Vantagem: a partir do nó atual, é possível avançar ou voltar um passo.");
    puts("Desvantagem: o ponteiro adicional ocupa memória e exige atualizar mais ligações.");
    puts("Exemplo: histórico de páginas com botões de voltar e avançar.");

    puts("\nLista circular");
    puts("O último nó aponta de volta para o primeiro. Ela pode ser simples ou dupla.");
    puts("Vantagem: ao chegar ao fim de uma rodada, o próximo participante já é o primeiro.");
    puts("Desvantagem: o percurso precisa parar ao voltar ao início para evitar um laço infinito.");
    puts("Exemplo: alternar a vez dos jogadores de um jogo de tabuleiro.");
    return 0;
}
