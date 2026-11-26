#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contato
{
    char nome[50];
    char telefone[20];

    struct Contato *proximo;
} Contato;

void cadastrar(Contato **inicio)
{
    Contato *novo = (Contato*) malloc(sizeof(Contato));
    Contato *aux;

    if (novo == NULL)
    {
        printf("Erro de memoria\n");
        return;
    }

    printf("Nome: ");
    scanf(" %49[^\n]", novo->nome);
    printf("Telefone: ");
    scanf(" %19[^\n]", novo->telefone);
    novo->proximo = NULL;

    if (*inicio == NULL)
        *inicio = novo;
    else
    {
        aux = *inicio;
        while (aux->proximo != NULL)
            aux = aux->proximo;
        aux->proximo = novo;
    }

    printf("Contato cadastrado!\n");
}

void buscar(Contato *inicio)
{
    char nome[50];
    Contato *aux = inicio;

    printf("Nome para buscar: ");
    scanf(" %49[^\n]", nome);

    while (aux != NULL)
    {
        if (strcmp(aux->nome, nome) == 0)
        {
            printf("Encontrado: %s - %s\n", aux->nome, aux->telefone);
            return;
        }
        aux = aux->proximo;
    }
    printf("Contato nao encontrado\n");
}

void remover(Contato **inicio)
{
    char nome[50];
    Contato *aux = *inicio, *ant = NULL;

    printf("Nome para remover: ");
    scanf(" %49[^\n]", nome);

    while (aux != NULL && strcmp(aux->nome, nome) != 0)
    {
        ant = aux;
        aux = aux->proximo;
    }

    if (aux == NULL)
    {
        printf("Contato nao encontrado\n");
        return;
    }

    if (ant == NULL)
        *inicio = aux->proximo;
    else
        ant->proximo = aux->proximo;

    free(aux);
    printf("Contato removido!\n");
}

void listar(Contato *inicio)
{
    Contato *aux = inicio;

    if (aux == NULL)
    {
        printf("Agenda vazia\n");
        return;
    }

    printf("\n--- CONTATOS ---\n");
    while (aux != NULL)
    {
        printf("Nome: %s | Telefone: %s\n", aux->nome, aux->telefone);
        aux = aux->proximo;
    }
}

void liberar(Contato **inicio)
{
    Contato *aux;
    while (*inicio != NULL)
    {
        aux = *inicio;
        *inicio = (*inicio)->proximo;
        free(aux);
    }
}

int main()
{
    Contato *agenda = NULL;
    int op;

    do
    {
        printf("\n=== AGENDA ===\n");
        printf("1 - Cadastrar\n");
        printf("2 - Buscar\n");
        printf("3 - Remover\n");
        printf("4 - Listar\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);

        switch (op)
        {
            case 1: cadastrar(&agenda); break;
            case 2: buscar(agenda); break;
            case 3: remover(&agenda); break;
            case 4: listar(agenda); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida\n");
        }
    } while (op != 0);

    liberar(&agenda);
    return 0;
}
