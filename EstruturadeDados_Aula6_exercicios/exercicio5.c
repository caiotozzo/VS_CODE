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
    printf("Lista: ");
    while (aux != NULL)
    {
        printf("%d -> ", aux->dado);
        aux = aux->proximo;
    }
    printf("NULL\n");
}

void removerInicio(No **inicio)
{
    No *aux;
    if (*inicio == NULL)
    {
        printf("Lista vazia!\n");
        return;
    }
    aux = *inicio;
    *inicio = aux->proximo;
    free(aux);
}

void removerFinal(No **inicio)
{
    No *aux, *ant = NULL;

    if (*inicio == NULL)
    {
        printf("Lista vazia!\n");
        return;
    }

    aux = *inicio;
    while (aux->proximo != NULL)
    {
        ant = aux;
        aux = aux->proximo;
    }

    if (ant == NULL)       // so tinha um elemento
        *inicio = NULL;
    else
        ant->proximo = NULL;

    free(aux);
}

void removerValor(No **inicio, int valor)
{
    No *aux = *inicio, *ant = NULL;

    while (aux != NULL && aux->dado != valor)
    {
        ant = aux;
        aux = aux->proximo;
    }

    if (aux == NULL)
    {
        printf("Valor %d nao esta na lista\n", valor);
        return;
    }

    if (ant == NULL)       // era o primeiro
        *inicio = aux->proximo;
    else
        ant->proximo = aux->proximo;

    free(aux);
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
    int op, valor;

    inserirFinal(&lista, 10);
    inserirFinal(&lista, 20);
    inserirFinal(&lista, 30);
    inserirFinal(&lista, 40);
    inserirFinal(&lista, 50);

    do
    {
        printf("\n");
        imprimir(lista);
        printf("1 - Remover do inicio\n");
        printf("2 - Remover do final\n");
        printf("3 - Remover um valor\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);

        switch (op)
        {
            case 1:
                removerInicio(&lista);
                imprimir(lista);
                break;
            case 2:
                removerFinal(&lista);
                imprimir(lista);
                break;
            case 3:
                printf("Valor: ");
                scanf("%d", &valor);
                removerValor(&lista, valor);
                imprimir(lista);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida\n");
        }
    } while (op != 0);

    liberar(&lista);
    return 0;
}
