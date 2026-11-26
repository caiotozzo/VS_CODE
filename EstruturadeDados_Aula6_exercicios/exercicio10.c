#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tarefa
{
    int id;
    char descricao[100];
    int concluida;

    struct Tarefa *proximo;
} Tarefa;

Tarefa* buscar(Tarefa *inicio, int id)
{
    Tarefa *aux = inicio;
    while (aux != NULL)
    {
        if (aux->id == id)
            return aux;
        aux = aux->proximo;
    }
    return NULL;
}

void cadastrar(Tarefa **inicio, int *proxId)
{
    Tarefa *nova = (Tarefa*) malloc(sizeof(Tarefa));
    Tarefa *aux;

    if (nova == NULL)
    {
        printf("Erro de memoria\n");
        return;
    }

    nova->id = *proxId;
    (*proxId)++;

    printf("Descricao: ");
    scanf(" %99[^\n]", nova->descricao);
    nova->concluida = 0;
    nova->proximo = NULL;

    if (*inicio == NULL)
        *inicio = nova;
    else
    {
        aux = *inicio;
        while (aux->proximo != NULL)
            aux = aux->proximo;
        aux->proximo = nova;
    }

    printf("Tarefa %d cadastrada!\n", nova->id);
}

void listar(Tarefa *inicio)
{
    Tarefa *aux = inicio;

    if (aux == NULL)
    {
        printf("Nenhuma tarefa cadastrada\n");
        return;
    }

    printf("\n--- TAREFAS ---\n");
    while (aux != NULL)
    {
        printf("[%d] %s - %s\n", aux->id, aux->descricao,
               aux->concluida ? "Concluida" : "Pendente");
        aux = aux->proximo;
    }
}

void localizar(Tarefa *inicio)
{
    int id;
    Tarefa *t;

    printf("ID da tarefa: ");
    scanf("%d", &id);

    t = buscar(inicio, id);
    if (t != NULL)
        printf("[%d] %s - %s\n", t->id, t->descricao,
               t->concluida ? "Concluida" : "Pendente");
    else
        printf("Tarefa nao encontrada\n");
}

void concluir(Tarefa *inicio)
{
    int id;
    Tarefa *t;

    printf("ID da tarefa: ");
    scanf("%d", &id);

    t = buscar(inicio, id);
    if (t != NULL)
    {
        t->concluida = 1;
        printf("Tarefa marcada como concluida!\n");
    }
    else
        printf("Tarefa nao encontrada\n");
}

void remover(Tarefa **inicio)
{
    int id;
    Tarefa *aux = *inicio, *ant = NULL;

    printf("ID da tarefa: ");
    scanf("%d", &id);

    while (aux != NULL && aux->id != id)
    {
        ant = aux;
        aux = aux->proximo;
    }

    if (aux == NULL)
    {
        printf("Tarefa nao encontrada\n");
        return;
    }

    if (ant == NULL)
        *inicio = aux->proximo;
    else
        ant->proximo = aux->proximo;

    free(aux);
    printf("Tarefa removida!\n");
}

void liberar(Tarefa **inicio)
{
    Tarefa *aux;
    int cont = 0;

    while (*inicio != NULL)
    {
        aux = *inicio;
        *inicio = (*inicio)->proximo;
        free(aux);
        cont++;
    }
    printf("%d tarefa(s) liberada(s) da memoria\n", cont);
}

int main()
{
    Tarefa *lista = NULL;
    int op, proxId = 1;

    do
    {
        printf("\n=== LISTA DE TAREFAS ===\n");
        printf("1 - Cadastrar tarefa\n");
        printf("2 - Listar tarefas\n");
        printf("3 - Localizar tarefa\n");
        printf("4 - Marcar como concluida\n");
        printf("5 - Remover tarefa\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);

        switch (op)
        {
            case 1: cadastrar(&lista, &proxId); break;
            case 2: listar(lista); break;
            case 3: localizar(lista); break;
            case 4: concluir(lista); break;
            case 5: remover(&lista); break;
            case 0: break;
            default: printf("Opcao invalida\n");
        }
    } while (op != 0);

    liberar(&lista);
    printf("Programa encerrado\n");
    return 0;
}
