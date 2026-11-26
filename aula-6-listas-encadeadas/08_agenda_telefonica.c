#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contato
{
    char nome[50];
    char telefone[20];
    struct Contato *proximo;
} Contato;

/* Lê uma linha inteira para aceitar espaços em nomes e telefones. */
int lerTexto(const char *pergunta, char *destino, int capacidade)
{
    char linha[256];
    while (1) {
        printf("%s", pergunta);
        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return 0;
        }

        int tamanho = (int)strcspn(linha, "\n");
        if (tamanho == (int)sizeof(linha) - 1) {
            int letra;
            do {
                letra = getchar();
            } while (letra != '\n' && letra != EOF);
        }
        linha[tamanho] = '\0';
        if (tamanho > 0 && tamanho < capacidade) {
            strcpy(destino, linha);
            return 1;
        }
        puts("Campo vazio ou longo demais. Tente novamente.");
    }
}

void cadastrar(Contato **inicio, const char *nome, const char *telefone)
{
    Contato *novo = malloc(sizeof(Contato));
    if (novo == NULL) {
        puts("Memória insuficiente.");
        return;
    }
    strcpy(novo->nome, nome);
    strcpy(novo->telefone, telefone);
    novo->proximo = *inicio;
    *inicio = novo;
    puts("Contato cadastrado.");
}

void buscarPorNome(const Contato *atual, const char *nome)
{
    int encontrados = 0;
    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            printf("%s - %s\n", atual->nome, atual->telefone);
            encontrados++;
        }
        atual = atual->proximo;
    }
    if (encontrados == 0) {
        puts("Contato não encontrado.");
    }
}

void removerContato(Contato **inicio, const char *nome)
{
    Contato *anterior = NULL;
    Contato *atual = *inicio;
    while (atual != NULL && strcmp(atual->nome, nome) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        puts("Contato não encontrado.");
        return;
    }

    if (anterior == NULL) {
        *inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }
    printf("Contato removido: %s - %s\n", atual->nome, atual->telefone);
    free(atual);
}

void listarContatos(const Contato *atual)
{
    if (atual == NULL) {
        puts("Agenda vazia.");
    }
    while (atual != NULL) {
        printf("%s - %s\n", atual->nome, atual->telefone);
        atual = atual->proximo;
    }
}

void liberarAgenda(Contato *inicio)
{
    while (inicio != NULL) {
        Contato *proximo = inicio->proximo;
        free(inicio);
        inicio = proximo;
    }
}

int main(void)
{
    Contato *inicio = NULL;
    char opcao[2], nome[50], telefone[20];

    while (1) {
        puts("\n1 - Cadastrar\n2 - Buscar por nome\n3 - Remover por nome\n4 - Listar\n0 - Sair");
        if (!lerTexto("Opção: ", opcao, sizeof(opcao)) || opcao[0] == '0') {
            break;
        }
        switch (opcao[0]) {
        case '1':
            if (lerTexto("Nome: ", nome, sizeof(nome)) &&
                lerTexto("Telefone: ", telefone, sizeof(telefone))) {
                cadastrar(&inicio, nome, telefone);
            }
            break;
        case '2':
            if (lerTexto("Nome exato: ", nome, sizeof(nome))) {
                buscarPorNome(inicio, nome);
            }
            break;
        case '3':
            if (lerTexto("Nome exato (remove o cadastro mais recente com esse nome): ",
                         nome, sizeof(nome))) {
                removerContato(&inicio, nome);
            }
            break;
        case '4':
            listarContatos(inicio);
            break;
        default:
            puts("Opção inválida.");
        }
    }
    liberarAgenda(inicio);
    return 0;
}
