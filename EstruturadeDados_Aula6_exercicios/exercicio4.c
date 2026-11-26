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

No* buscar(No *inicio, int valor, int *posicao)
{
    No *aux = inicio;
    int pos = 1;

    while (aux != NULL)
    {
        if (aux->dado == valor)
        {
            *posicao = pos;
            return aux;
        }
        aux = aux->proximo;
        pos++;
    }
    return NULL;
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
    No *achou;
    int valor, pos;

    inserirFinal(&lista, 10);
    inserirFinal(&lista, 20);
    inserirFinal(&lista, 30);
    inserirFinal(&lista, 40);
    imprimir(lista);

    printf("Digite o valor que deseja buscar: ");
    scanf("%d", &valor);

    achou = buscar(lista, valor, &pos);

    if (achou != NULL)
    {
        printf("Valor encontrado!\n");
        printf("Endereco do no: %p\n", (void*) achou);
        printf("Posicao na lista: %d\n", pos);
    }
    else
    {
        printf("Valor nao encontrado (NULL)\n");
    }

    liberar(&lista);
    return 0;
}
