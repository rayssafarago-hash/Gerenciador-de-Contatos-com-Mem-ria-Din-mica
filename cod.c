#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contato {
    char nome[101];
    char telefone[21];
    char email[101];
    struct Contato *proximo;
} Contato;

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int validar_email(char email[]) {
    return strchr(email, '@') != NULL;
}

Contato* criar_contato() {
    Contato *novo = malloc(sizeof(Contato));

    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        return NULL;
    }

    printf("Nome: ");
    fgets(novo->nome, 101, stdin);
    novo->nome[strcspn(novo->nome, "\n")] = '\0';

    printf("Telefone: ");
    fgets(novo->telefone, 21, stdin);
    novo->telefone[strcspn(novo->telefone, "\n")] = '\0';

    do {
        printf("E-mail: ");
        fgets(novo->email, 101, stdin);
        novo->email[strcspn(novo->email, "\n")] = '\0';

        if (!validar_email(novo->email)) {
            printf("E-mail invalido. O e-mail deve conter '@'.\n");
        }
    } while (!validar_email(novo->email));

    novo->proximo = NULL;
    return novo;
}

void exibir_contato(Contato *contato) {
    printf("\nNome: %s\n", contato->nome);
    printf("Telefone: %s\n", contato->telefone);
    printf("E-mail: %s\n", contato->email);
}

void listar_todos(Contato *lista) {
    if (lista == NULL) {
        printf("\nNenhum contato cadastrado.\n");
        return;
    }

    printf("\n--- Lista de Contatos ---\n");

    Contato *atual = lista;

    while (atual != NULL) {
        exibir_contato(atual);
        atual = atual->proximo;
    }
}

Contato* buscar_contato(Contato *lista, char nome[]) {
    Contato *atual = lista;

    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}

int contar_contatos(Contato *lista) {
    int contador = 0;
    Contato *atual = lista;

    while (atual != NULL) {
        contador++;
        atual = atual->proximo;
    }

    return contador;
}

Contato* remover_contato(Contato *lista, char nome[]) {
    Contato *atual = lista;
    Contato *anterior = NULL;

    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            if (anterior == NULL) {
                lista = atual->proximo;
            } else {
                anterior->proximo = atual->proximo;
            }

            free(atual);
            printf("Contato removido com sucesso.\n");
            return lista;
        }

        anterior = atual;
        atual = atual->proximo;
    }

    printf("Contato nao encontrado.\n");
    return lista;
}

void liberar_memoria(Contato *lista) {
    Contato *atual = lista;

    while (atual != NULL) {
        Contato *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
}

int main() {
    Contato *lista = NULL;
    int opcao;
    char nomeBusca[101];

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Adicionar contato\n");
        printf("2 - Listar todos os contatos\n");
        printf("3 - Buscar contato pelo nome\n");
        printf("4 - Remover contato\n");
        printf("5 - Contar contatos\n");
        printf("0 - Encerrar programa\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida.\n");
            limpar_buffer();
            continue;
        }

        limpar_buffer();

        switch (opcao) {
            case 1: {
                Contato *novo = criar_contato();

                if (novo != NULL) {
                    novo->proximo = lista;
                    lista = novo;
                    printf("Contato adicionado com sucesso.\n");
                }
                break;
            }

            case 2:
                listar_todos(lista);
                break;

            case 3: {
                printf("Digite o nome para buscar: ");
                fgets(nomeBusca, 101, stdin);
                nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

                Contato *resultado = buscar_contato(lista, nomeBusca);

                if (resultado != NULL) {
                    printf("\nContato encontrado:\n");
                    exibir_contato(resultado);
                } else {
                    printf("Contato nao encontrado.\n");
                }
                break;
            }

            case 4:
                printf("Digite o nome do contato a remover: ");
                fgets(nomeBusca, 101, stdin);
                nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

                lista = remover_contato(lista, nomeBusca);
                break;

            case 5:
                printf("Total de contatos cadastrados: %d\n", contar_contatos(lista));
                break;

            case 0:
                liberar_memoria(lista);
                printf("Memoria liberada. Programa encerrado.\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}