#include <stdlib.h>
#include <stdio.h>
#include "lista.h"

// exercicio 2
Lista* criar_lista() {
    Lista *lista = (Lista*) malloc(sizeof(Lista));
    if (lista == NULL) return NULL;
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
    return lista;
}

int esta_vazia(Lista *lista) {
    return lista->tamanho == 0;
}

int obter_tamanho(Lista *lista) {
    return lista->tamanho;
}

void destruir_lista(Lista *lista) {
    Nodo *atual = lista->inicio;
    while (atual != NULL) {
        Nodo *proximo = atual->proximo;
        destruir_nodo(atual);
        atual = proximo;
    }
    free(lista);
}

// exercicio 3 - insere no inicio
int inserir_inicio(Lista *lista, int valor) {
    Nodo *novo = criar_nodo(valor);
    if (novo == NULL) return 0;

    if (esta_vazia(lista)) {
        lista->inicio = novo;
        lista->fim = novo;
    } else {
        novo->proximo = lista->inicio;
        lista->inicio->anterior = novo;
        lista->inicio = novo;
    }

    lista->tamanho++;
    return 1;
}

// exercicio 4 - insere no fim
int inserir_fim(Lista *lista, int valor) {
    Nodo *novo = criar_nodo(valor);
    if (novo == NULL) return 0;

    if (esta_vazia(lista)) {
        lista->inicio = novo;
        lista->fim = novo;
    } else {
        novo->anterior = lista->fim;
        lista->fim->proximo = novo;
        lista->fim = novo;
    }

    lista->tamanho++;
    return 1;
}

// exercicio 5 - impressao
void imprimir_inicio_fim(Lista *lista) {
    Nodo *atual = lista->inicio;
    while (atual != NULL) {
        printf("%d ", atual->valor);
        atual = atual->proximo;
    }
    printf("\n");
}

void imprimir_fim_inicio(Lista *lista) {
    Nodo *atual = lista->fim;
    while (atual != NULL) {
        printf("%d ", atual->valor);
        atual = atual->anterior;
    }
    printf("\n");
}

// exercicio 6 - remove do inicio
int remover_inicio(Lista *lista, int *valor_removido) {
    if (esta_vazia(lista)) return 0;

    Nodo *removido = lista->inicio;
    *valor_removido = removido->valor;

    if (lista->tamanho == 1) {
        lista->inicio = NULL;
        lista->fim = NULL;
    } else {
        lista->inicio = removido->proximo;
        lista->inicio->anterior = NULL;
    }

    destruir_nodo(removido);
    lista->tamanho--;
    return 1;
}

// exercicio 7 - remove do fim
int remover_fim(Lista *lista, int *valor_removido) {
    if (esta_vazia(lista)) return 0;

    Nodo *removido = lista->fim;
    *valor_removido = removido->valor;

    if (lista->tamanho == 1) {
        lista->inicio = NULL;
        lista->fim = NULL;
    } else {
        lista->fim = removido->anterior;
        lista->fim->proximo = NULL;
    }

    destruir_nodo(removido);
    lista->tamanho--;
    return 1;
}

// exercicio 8 - busca pelo valor
Nodo* buscar(Lista *lista, int valor) {
    Nodo *atual = lista->inicio;
    while (atual != NULL) {
        if (atual->valor == valor) return atual;
        atual = atual->proximo;
    }
    return NULL;
}

// exercicio 9 - insere em posicao especifica
int inserir_posicao(Lista *lista, int valor, int posicao) {
    if (posicao < 0 || posicao > lista->tamanho) return 0;

    if (posicao == 0) return inserir_inicio(lista, valor);
    if (posicao == lista->tamanho) return inserir_fim(lista, valor);

    Nodo *novo = criar_nodo(valor);
    if (novo == NULL) return 0;

    // caminha ate o nodo na posicao desejada
    Nodo *atual = lista->inicio;
    for (int i = 0; i < posicao; i++) {
        atual = atual->proximo;
    }

    // encadeia o novo nodo entre o anterior e o atual
    Nodo *ant = atual->anterior;
    novo->proximo = atual;
    novo->anterior = ant;
    ant->proximo = novo;
    atual->anterior = novo;

    lista->tamanho++;
    return 1;
}

// exercicio 10 - remove primeira ocorrencia do valor
int remover_valor(Lista *lista, int valor) {
    Nodo *alvo = buscar(lista, valor);
    if (alvo == NULL) return 0;

    // reusa as funcoes de remocao de extremidade quando possivel
    if (alvo == lista->inicio) {
        int descartado;
        return remover_inicio(lista, &descartado);
    }
    if (alvo == lista->fim) {
        int descartado;
        return remover_fim(lista, &descartado);
    }

    // nodo no meio: ajusta os vizinhos
    alvo->anterior->proximo = alvo->proximo;
    alvo->proximo->anterior = alvo->anterior;
    destruir_nodo(alvo);
    lista->tamanho--;
    return 1;
}
