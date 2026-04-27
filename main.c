#include <stdio.h>
#include "lista.h"
#include "lista_alunos.h"

void testar_lista_inteiros() {
    printf("========== Lista de Inteiros ==========\n");

    Lista *l = criar_lista();

    // ex3 e ex4 - insercoes
    inserir_fim(l, 20);
    inserir_fim(l, 30);
    inserir_fim(l, 40);
    inserir_inicio(l, 10);

    printf("Inicio -> fim:   "); imprimir_inicio_fim(l);
    printf("Fim -> inicio:   "); imprimir_fim_inicio(l);
    printf("Tamanho: %d\n", obter_tamanho(l));

    // ex8 - busca
    Nodo *encontrado = buscar(l, 30);
    printf("Busca por 30: %s\n", encontrado ? "encontrado" : "nao encontrado");
    encontrado = buscar(l, 99);
    printf("Busca por 99: %s\n", encontrado ? "encontrado" : "nao encontrado");

    // ex9 - insercao em posicao
    inserir_posicao(l, 25, 2);
    printf("Apos inserir 25 na posicao 2: "); imprimir_inicio_fim(l);

    // ex10 - remocao por valor
    remover_valor(l, 25);
    printf("Apos remover_valor(25):       "); imprimir_inicio_fim(l);

    // ex6 - remocao do inicio
    int val;
    remover_inicio(l, &val);
    printf("Removido do inicio: %d | Lista: ", val); imprimir_inicio_fim(l);

    // ex7 - remocao do fim
    remover_fim(l, &val);
    printf("Removido do fim:    %d | Lista: ", val); imprimir_inicio_fim(l);

    destruir_lista(l);
}

void testar_lista_alunos() {
    printf("\n========== Lista de Alunos ==========\n");

    ListaAlunos *la = criar_lista_alunos();

    Aluno a1 = {101, "Ana",    8.5f};
    Aluno a2 = {102, "Bruno",  5.0f};
    Aluno a3 = {103, "Carla",  7.0f};
    Aluno a4 = {104, "Diego",  4.5f};
    Aluno a5 = {105, "Elena",  9.0f};

    inserir_aluno_fim(la, a1);
    inserir_aluno_fim(la, a2);
    inserir_aluno_fim(la, a3);
    inserir_aluno_inicio(la, a4);
    inserir_aluno_fim(la, a5);

    imprimir_aprovados(la);
    imprimir_reprovados(la);

    // busca por matricula
    NodoAluno *n = buscar_por_matricula(la, 102);
    printf("\nBusca matricula 102: %s\n", n ? n->aluno.nome : "nao encontrado");

    // remocao por matricula
    remover_por_matricula(la, 102);
    printf("Apos remover matricula 102:\n");
    imprimir_aprovados(la);
    imprimir_reprovados(la);

    destruir_lista_alunos(la);
}

int main() {
    testar_lista_inteiros();
    testar_lista_alunos();
    return 0;
}
