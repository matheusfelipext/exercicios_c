# Aula 6 — Listas encadeadas em C

Cada arquivo `.c` é um programa independente. Os exercícios 1 a 7 e 9 usam valores de exemplo. A agenda e a lista de tarefas têm menus para usar pelo teclado. No desafio extra, o programa apresenta a comparação entre as três estruturas e o código indica as fontes da pesquisa.

| Exercício | Arquivo |
| --- | --- |
| 1. Estrutura de um nó | [01_estrutura_do_no.c](01_estrutura_do_no.c) |
| 2. Inserção no início | [02_insercao_no_inicio.c](02_insercao_no_inicio.c) |
| 3. Inserção no final | [03_insercao_no_final.c](03_insercao_no_final.c) |
| 4. Busca sequencial | [04_busca_sequencial.c](04_busca_sequencial.c) |
| 5. Remoção no início, no final e por valor | [05_remocao.c](05_remocao.c) |
| 6. Estatísticas em uma passagem | [06_estatisticas.c](06_estatisticas.c) |
| 7. Inserção em ordem crescente | [07_lista_ordenada.c](07_lista_ordenada.c) |
| 8. Agenda telefônica | [08_agenda_telefonica.c](08_agenda_telefonica.c) |
| 9. União de duas listas | [09_uniao_de_listas.c](09_uniao_de_listas.c) |
| 10. Lista de tarefas | [10_lista_de_tarefas.c](10_lista_de_tarefas.c) |
| Extra. Listas simples, duplas e circulares | [desafio_extra.c](desafio_extra.c) |

## Como executar

Para compilar a agenda, abra o terminal na pasta da aula e execute `gcc -std=c11 -Wall -Wextra 08_agenda_telefonica.c -o agenda`. No PowerShell do Windows, inicie o programa com `.\agenda.exe`. No Linux ou macOS, use `./agenda`.

Para experimentar outro exercício, troque o nome do arquivo no comando de compilação.
