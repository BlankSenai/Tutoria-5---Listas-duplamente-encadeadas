#ifndef LISTA_H
#define LISTA_H

#include "nodo.h"

typedef struct {
    Nodo *inicio;
    Nodo *fim;
    int tamanho;
} Lista;

// exercicio 2 - estrutura base
Lista* criar_lista();
int esta_vazia(Lista *lista);
int obter_tamanho(Lista *lista);
void destruir_lista(Lista *lista);

// exercicio 3 e 4 - insercoes
int inserir_inicio(Lista *lista, int valor);
int inserir_fim(Lista *lista, int valor);

// exercicio 5 - impressao
void imprimir_inicio_fim(Lista *lista);
void imprimir_fim_inicio(Lista *lista);

// exercicio 6 e 7 - remocoes por extremidade
int remover_inicio(Lista *lista, int *valor_removido);
int remover_fim(Lista *lista, int *valor_removido);

// exercicio 8 - busca
Nodo* buscar(Lista *lista, int valor);

// exercicio 9 - insercao por posicao
int inserir_posicao(Lista *lista, int valor, int posicao);

// exercicio 10 - remocao por valor
int remover_valor(Lista *lista, int valor);

#endif
