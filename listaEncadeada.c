#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No* prev;
    struct No* next;
} No;

typedef struct {
    No* head;
    No* tail;
} Lista;

void criarLista(Lista* l) {
    l->head = (No*) malloc(sizeof(No));
    l->tail = (No*) malloc(sizeof(No));
    
    l->head->next = l->tail;
    l->head->prev = NULL;
    l->tail->prev = l->head;
    l->tail->next = NULL;
}

void inserirInicio(Lista* l, int val) {
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = val;

    No* vizinhoDir = l->head->next;

    novo->prev = l->head;
    novo->next = vizinhoDir;
    
    l->head->next = novo;
    vizinhoDir->prev = novo;
}

void inserirFim(Lista* l, int val) {
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = val;

    No* vizinhoEsq = l->tail->prev;

    novo->prev = vizinhoEsq;
    novo->next = l->tail;

    vizinhoEsq->next = novo;
    l->tail->prev = novo;
}

void removerInicio(Lista* l) {
    if (l->head->next == l->tail) return; 

    No* remover = l->head->next;
    No* vizinhoDir = remover->next;

    l->head->next = vizinhoDir;
    vizinhoDir->prev = l->head;

    free(remover);
}

void removerFim(Lista* l) {
    if (l->tail->prev == l->head) return; 

    No* remover = l->tail->prev;
    No* vizinhoEsq = remover->prev;

    vizinhoEsq->next = l->tail;
    l->tail->prev = vizinhoEsq;

    free(remover);
}

void printFrente(Lista* l) {
    No* atual = l->head->next;
    printf("Head -> ");
    while (atual != l->tail) {
        printf("%d -> ", atual->valor);
        atual = atual->next;
    }
    printf("Tail\n");
}

void printTras(Lista* l) {
    No* atual = l->tail->prev;
    printf("Tail -> ");
    while (atual != l->head) {
        printf("%d -> ", atual->valor);
        atual = atual->prev;
    }
    printf("Head\n");
}

void deletarLista(Lista* l) {
    while (l->head->next != l->tail) {
        removerInicio(l);
    }
    free(l->head);
    free(l->tail);
}

int main() {
    Lista lista;
    criarLista(&lista);

    printf("--- Teste Lista ---\n");
    inserirFim(&lista, 10);
    inserirFim(&lista, 20);
    inserirFim(&lista, 30);
    inserirFim(&lista, 40);

    printf("Lista: ");
    printFrente(&lista);

    printf("Removendo ultimo...\n");
    removerFim(&lista);

    printf("Normal: "); printFrente(&lista);
    printf("Inverso: "); printTras(&lista);

    deletarLista(&lista);
    return 0;
}