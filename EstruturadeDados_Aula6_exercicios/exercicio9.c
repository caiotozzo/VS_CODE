#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

void inserirFinal(No **inicio, int valor)
{
    No *novo = (No*) malloc(sizeof(No));
    No *aux;
    novo->dado = valor;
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
}

void imprimir(No *inicio)
{
    No *aux = inicio;
    while (aux != NULL)
    {
        printf("%d", aux->dado);
        if (aux->proximo != NULL)
            printf(" -> ");
        aux = aux->proximo;
    }
    printf("\n");
}

// liga o ultimo no da lista1 no primeiro da lista2
void unir(No **lista1, No **lista2)
{
    No *aux;

    if (*lista1 == NULL)
    {
        *lista1 = *lista2;
    }
    else
    {
        aux = *lista1;
        while (aux->proximo != NULL)
            aux = aux->proximo;
        aux->proximo = *lista2;
    }

    *lista2 = NULL;   // a lista2 agora faz parte da lista1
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
    No *lista1 = NULL;
    No *lista2 = NULL;

    inserirFinal(&lista1, 10);
    inserirFinal(&lista1, 20);
    inserirFinal(&lista1, 30);

    inserirFinal(&lista2, 40);
    inserirFinal(&lista2, 50);
    inserirFinal(&lista2, 60);

    printf("Lista 1: ");
    imprimir(lista1);
    printf("Lista 2: ");
    imprimir(lista2);

    unir(&lista1, &lista2);

    printf("Resultado: ");
    imprimir(lista1);

    liberar(&lista1);
    return 0;
}
