#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* dados;
    int capacidade;
    int tamanho;
} Sequencia;

void criarSequencia(Sequencia* seq) {
    seq->capacidade = 5;
    seq->tamanho = 0;
    seq->dados = (int*) malloc(seq->capacidade * sizeof(int));
}

void deletarSequencia(Sequencia* seq) {
    free(seq->dados);
}

void verificarCapacidade(Sequencia* seq) {
    if (seq->tamanho == seq->capacidade) {
        int novaCap = seq->capacidade * 2;
        int* novosDados = (int*) malloc(novaCap * sizeof(int));

        for (int i = 0; i < seq->tamanho; i++) {
            novosDados[i] = seq->dados[i];
        }

        free(seq->dados);
        seq->dados = novosDados;
        seq->capacidade = novaCap;
    }
}

void insert(Sequencia* seq, int pos, int elem) {
    if (pos < 0 || pos > seq->tamanho) {
        printf("Posicao invalida!\n");
        return;
    }

    verificarCapacidade(seq);

    for (int i = seq->tamanho; i > pos; i--) {
        seq->dados[i] = seq->dados[i - 1];
    }

    seq->dados[pos] = elem;
    seq->tamanho++;
}

void remover(Sequencia* seq, int pos) {
    if (pos < 0 || pos >= seq->tamanho) {
        printf("Posicao invalida!\n");
        return;
    }

    for (int i = pos; i < seq->tamanho - 1; i++) {
        seq->dados[i] = seq->dados[i + 1];
    }
    seq->tamanho--;
}

void print(Sequencia* seq) {
    printf("[ ");
    for (int i = 0; i < seq->tamanho; i++) {
        printf("%d ", seq->dados[i]);
    }
    printf("]\n");
}

int main() {
    Sequencia seq;
    criarSequencia(&seq);

    printf("--- Teste Sequencia ---\n");
    for (int i = 0; i < 10; i++) {
        insert(&seq, i, (i + 1) * 10);
    }

    printf("Antes: ");
    print(&seq);

    remover(&seq, 4);
    remover(&seq, 4);

    printf("Depois: ");
    print(&seq);

    deletarSequencia(&seq);
    return 0;
}