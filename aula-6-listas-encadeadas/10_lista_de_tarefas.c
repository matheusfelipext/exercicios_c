#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

typedef struct Tarefa
{
    int id;
    char descricao[100];
    int concluida;
    struct Tarefa *proximo;
} Tarefa;

/* Lê uma linha inteira para aceitar espaços em descrições. */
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

int lerId(int *id)
{
    char texto[32];
    while (lerTexto("ID da tarefa: ", texto, sizeof(texto))) {
        char *fim;
        errno = 0;
        long numero = strtol(texto, &fim, 10);
        if (errno == 0 && *fim == '\0' && numero > 0 && numero <= INT_MAX) {
            *id = (int)numero;
            return 1;
        }
        puts("Digite um ID inteiro positivo.");
    }
    return 0;
}

void cadastrarTarefa(Tarefa **inicio, int *ultimoId, const char *descricao)
{
    if (*ultimoId == INT_MAX) {
        puts("Todos os identificadores já foram usados.");
        return;
    }
    Tarefa *nova = malloc(sizeof(Tarefa));
    if (nova == NULL) {
        puts("Memória insuficiente.");
        return;
    }

    (*ultimoId)++;
    nova->id = *ultimoId;
    strcpy(nova->descricao, descricao);
    nova->concluida = 0;
    nova->proximo = *inicio;
    *inicio = nova;
    printf("Tarefa cadastrada com ID %d.\n", nova->id);
}

Tarefa *localizarTarefa(Tarefa *atual, int id)
{
    while (atual != NULL && atual->id != id) {
        atual = atual->proximo;
    }
    return atual;
}

void mostrarTarefa(const Tarefa *tarefa)
{
    const char *situacao = "pendente";
    if (tarefa->concluida) {
        situacao = "concluída";
    }
    printf("%d - %s (%s)\n", tarefa->id, tarefa->descricao, situacao);
}

void listarTarefas(const Tarefa *atual)
{
    if (atual == NULL) {
        puts("Lista de tarefas vazia.");
    }
    while (atual != NULL) {
        mostrarTarefa(atual);
        atual = atual->proximo;
    }
}

void concluirTarefa(Tarefa *inicio, int id)
{
    Tarefa *tarefa = localizarTarefa(inicio, id);
    if (tarefa == NULL) {
        puts("Tarefa não encontrada.");
    } else {
        tarefa->concluida = 1;
        mostrarTarefa(tarefa);
    }
}

void removerTarefa(Tarefa **inicio, int id)
{
    Tarefa *anterior = NULL;
    Tarefa *atual = *inicio;
    while (atual != NULL && atual->id != id) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        puts("Tarefa não encontrada.");
        return;
    }

    if (anterior == NULL) {
        *inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }
    free(atual);
    puts("Tarefa removida.");
}

void liberarTarefas(Tarefa *inicio)
{
    while (inicio != NULL) {
        Tarefa *proxima = inicio->proximo;
        free(inicio);
        inicio = proxima;
    }
}

int main(void)
{
    Tarefa *inicio = NULL;
    int ultimoId = 0;
    int id;
    char opcao[2], descricao[100];

    while (1) {
        puts("\n1 - Cadastrar\n2 - Listar\n3 - Localizar por ID\n4 - Concluir\n5 - Remover\n0 - Sair");
        if (!lerTexto("Opção: ", opcao, sizeof(opcao)) || opcao[0] == '0') {
            break;
        }
        switch (opcao[0]) {
        case '1':
            if (lerTexto("Descrição: ", descricao, sizeof(descricao))) {
                cadastrarTarefa(&inicio, &ultimoId, descricao);
            }
            break;
        case '2':
            listarTarefas(inicio);
            break;
        case '3':
            if (lerId(&id)) {
                Tarefa *encontrada = localizarTarefa(inicio, id);
                if (encontrada == NULL) {
                    puts("Tarefa não encontrada.");
                } else {
                    mostrarTarefa(encontrada);
                }
            }
            break;
        case '4':
            if (lerId(&id)) {
                concluirTarefa(inicio, id);
            }
            break;
        case '5':
            if (lerId(&id)) {
                removerTarefa(&inicio, id);
            }
            break;
        default:
            puts("Opção inválida.");
        }
    }
    liberarTarefas(inicio);
    return 0;
}
