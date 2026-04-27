#include <stdlib.h>
#include <stdio.h>
#include "lista_alunos.h"

ListaAlunos* criar_lista_alunos() {
    ListaAlunos *lista = (ListaAlunos*) malloc(sizeof(ListaAlunos));
    if (lista == NULL) return NULL;
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
    return lista;
}

void destruir_lista_alunos(ListaAlunos *lista) {
    NodoAluno *atual = lista->inicio;
    while (atual != NULL) {
        NodoAluno *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    free(lista);
}

// cria um novo nodo de aluno
static NodoAluno* criar_nodo_aluno(Aluno aluno) {
    NodoAluno *novo = (NodoAluno*) malloc(sizeof(NodoAluno));
    if (novo == NULL) return NULL;
    novo->aluno = aluno;
    novo->anterior = NULL;
    novo->proximo = NULL;
    return novo;
}

int inserir_aluno_inicio(ListaAlunos *lista, Aluno aluno) {
    NodoAluno *novo = criar_nodo_aluno(aluno);
    if (novo == NULL) return 0;

    if (lista->tamanho == 0) {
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

int inserir_aluno_fim(ListaAlunos *lista, Aluno aluno) {
    NodoAluno *novo = criar_nodo_aluno(aluno);
    if (novo == NULL) return 0;

    if (lista->tamanho == 0) {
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

NodoAluno* buscar_por_matricula(ListaAlunos *lista, int matricula) {
    NodoAluno *atual = lista->inicio;
    while (atual != NULL) {
        if (atual->aluno.matricula == matricula) return atual;
        atual = atual->proximo;
    }
    return NULL;
}

int remover_por_matricula(ListaAlunos *lista, int matricula) {
    NodoAluno *alvo = buscar_por_matricula(lista, matricula);
    if (alvo == NULL) return 0;

    if (alvo->anterior != NULL)
        alvo->anterior->proximo = alvo->proximo;
    else
        lista->inicio = alvo->proximo;

    if (alvo->proximo != NULL)
        alvo->proximo->anterior = alvo->anterior;
    else
        lista->fim = alvo->anterior;

    free(alvo);
    lista->tamanho--;
    return 1;
}

void imprimir_aprovados(ListaAlunos *lista) {
    printf("--- Aprovados (media >= 7.0) ---\n");
    NodoAluno *atual = lista->inicio;
    while (atual != NULL) {
        if (atual->aluno.media >= 7.0f)
            printf("Matricula: %d | Nome: %s | Media: %.1f\n",
                   atual->aluno.matricula, atual->aluno.nome, atual->aluno.media);
        atual = atual->proximo;
    }
}

void imprimir_reprovados(ListaAlunos *lista) {
    printf("--- Reprovados (media < 7.0) ---\n");
    NodoAluno *atual = lista->inicio;
    while (atual != NULL) {
        if (atual->aluno.media < 7.0f)
            printf("Matricula: %d | Nome: %s | Media: %.1f\n",
                   atual->aluno.matricula, atual->aluno.nome, atual->aluno.media);
        atual = atual->proximo;
    }
}
