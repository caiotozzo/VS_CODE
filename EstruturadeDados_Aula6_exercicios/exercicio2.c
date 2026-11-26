#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

void inserirInicio(No **inicio, int valor)
{
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL)
    {
        printf("Erro de memoria\n");
        return;
    }
    novo->dado = valor;
    novo->proximo = *inicio;
    *inicio = novo;
}

void imprimir(No *inicio)
{
    No *aux = inicio;
    printf("Lista: ");
    while (aux != NULL)
    {
        printf("%d -> ", aux->dado);
        aux = aux->proximo;
    }
    printf("NULL\n");
}

void liberar(No **inicio)
{
    No *aux;
    while (*inicio != NULL)
    {
        aux = *inicio;
        *inicio = (*inicio)->proximo;
        free(aux);
    }
}

int main()
{
    No *lista = NULL;
    int valor, op;

    do
    {
        printf("Digite um valor para inserir no inicio: ");
        scanf("%d", &valor);
        inserirInicio(&lista, valor);
        imprimir(lista);

        printf("Inserir outro? (1-Sim 0-Nao): ");
        scanf("%d", &op);
    } while (op == 1);

    liberar(&lista);
    return 0;
}
