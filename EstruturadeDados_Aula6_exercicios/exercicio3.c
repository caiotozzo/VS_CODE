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

    if (novo == NULL)
    {
        printf("Erro de memoria\n");
        return;
    }
    novo->dado = valor;
    novo->proximo = NULL;

    if (*inicio == NULL)
    {
        *inicio = novo;
    }
    else
    {
        aux = *inicio;
        while (aux->proximo != NULL)   // anda ate o ultimo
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
        printf("Digite um valor para inserir no final: ");
        scanf("%d", &valor);
        inserirFinal(&lista, valor);
        imprimir(lista);

        printf("Inserir outro? (1-Sim 0-Nao): ");
        scanf("%d", &op);
    } while (op == 1);

    /*
      Comparacao:
      - Insercao no inicio: so cria o no e muda o ponteiro inicio, nao precisa percorrer nada.
      - Insercao no final: precisa percorrer a lista toda ate achar o ultimo no (proximo == NULL)
        pra depois ligar o novo nele.
      Quem percorre a lista e a insercao no FINAL.
    */
    printf("\nA insercao no final percorre a lista ate o ultimo no.\n");
    printf("A insercao no inicio nao percorre, so muda o ponteiro do inicio.\n");

    liberar(&lista);
    return 0;
}
