#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

void inserirOrdenado(No **inicio, int valor)
{
    No *novo = (No*) malloc(sizeof(No));
    No *aux, *ant = NULL;

    novo->dado = valor;
    novo->proximo = NULL;

    aux = *inicio;
    // procura o primeiro no maior que o valor
    while (aux != NULL && aux->dado < valor)
    {
        ant = aux;
        aux = aux->proximo;
    }

    if (ant == NULL)    // vai no comeco
    {
        novo->proximo = *inicio;
        *inicio = novo;
    }
    else                // vai no meio ou no fim
    {
        novo->proximo = aux;
        ant->proximo = novo;
    }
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
        printf("Digite um valor: ");
        scanf("%d", &valor);
        inserirOrdenado(&lista, valor);
        imprimir(lista);

        printf("Inserir outro? (1-Sim 0-Nao): ");
        scanf("%d", &op);
    } while (op == 1);

    liberar(&lista);
    return 0;
}
