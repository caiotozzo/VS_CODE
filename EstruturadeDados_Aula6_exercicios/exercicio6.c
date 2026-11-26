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

// calcula tudo percorrendo a lista uma vez so
void estatisticas(No *inicio, int *qtd, int *maior, int *menor, int *soma, float *media)
{
    No *aux = inicio;

    *qtd = 0;
    *soma = 0;
    *media = 0;

    if (inicio == NULL)
        return;

    *maior = inicio->dado;
    *menor = inicio->dado;

    while (aux != NULL)
    {
        (*qtd)++;
        *soma = *soma + aux->dado;

        if (aux->dado > *maior)
            *maior = aux->dado;
        if (aux->dado < *menor)
            *menor = aux->dado;

        aux = aux->proximo;
    }

    *media = (float) *soma / *qtd;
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
    int n, i, valor;
    int qtd, maior, menor, soma;
    float media;

    printf("Quantos valores deseja inserir? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Valor %d: ", i + 1);
        scanf("%d", &valor);
        inserirFinal(&lista, valor);
    }

    imprimir(lista);

    if (lista == NULL)
    {
        printf("Lista vazia\n");
        return 0;
    }

    estatisticas(lista, &qtd, &maior, &menor, &soma, &media);

    printf("Quantidade: %d\n", qtd);
    printf("Maior: %d\n", maior);
    printf("Menor: %d\n", menor);
    printf("Soma: %d\n", soma);
    printf("Media: %.2f\n", media);

    liberar(&lista);
    return 0;
}
