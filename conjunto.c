#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* dados;
    int capacidade;
    int tamanho;
} Conjunto;

void criarConjunto(Conjunto* c) {
    c->capacidade = 10;
    c->tamanho = 0;
    c->dados = (int*) malloc(c->capacidade * sizeof(int));
}

void deletarConjunto(Conjunto* c) {
    free(c->dados);
}

int contains(Conjunto* c, int elem) {
    for (int i = 0; i < c->tamanho; i++) {
        if (c->dados[i] == elem) return 1; 
    }
    return 0; 
}

void add(Conjunto* c, int elem) {
    if (contains(c, elem)) return;

    if (c->tamanho == c->capacidade) {
        int novaCap = c->capacidade * 2;
        int* novosDados = (int*) malloc(novaCap * sizeof(int));
        for(int i=0; i<c->tamanho; i++) novosDados[i] = c->dados[i];
        free(c->dados);
        c->dados = novosDados;
        c->capacidade = novaCap;
    }
    c->dados[c->tamanho] = elem;
    c->tamanho++;
}

void print(Conjunto* c) {
    printf("{ ");
    for (int i = 0; i < c->tamanho; i++) {
        printf("%d ", c->dados[i]);
    }
    printf("}\n");
}


Conjunto* uniao(Conjunto* A, Conjunto* B) {
    Conjunto* C = (Conjunto*) malloc(sizeof(Conjunto));
    criarConjunto(C);

    for(int i=0; i < A->tamanho; i++) add(C, A->dados[i]);
    for(int i=0; i < B->tamanho; i++) add(C, B->dados[i]);
    
    return C;
}

Conjunto* intersecao(Conjunto* A, Conjunto* B) {
    Conjunto* C = (Conjunto*) malloc(sizeof(Conjunto));
    criarConjunto(C);

    for(int i=0; i < A->tamanho; i++) {
        if (contains(B, A->dados[i])) {
            add(C, A->dados[i]);
        }
    }
    return C;
}

int main() {
    Conjunto A, B;
    criarConjunto(&A);
    criarConjunto(&B);

    add(&A, 1); add(&A, 2); add(&A, 3); add(&A, 5);
    add(&B, 3); add(&B, 4); add(&B, 5); add(&B, 6);

    printf("--- Teste Conjunto ---\n");
    printf("A: "); print(&A);
    printf("B: "); print(&B);

    Conjunto* C_uniao = uniao(&A, &B);
    printf("Uniao: "); print(C_uniao);

    Conjunto* C_inter = intersecao(&A, &B);
    printf("Intersecao: "); print(C_inter);

    deletarConjunto(&A);
    deletarConjunto(&B);
    deletarConjunto(C_uniao); free(C_uniao);
    deletarConjunto(C_inter); free(C_inter);
    
    return 0;
}