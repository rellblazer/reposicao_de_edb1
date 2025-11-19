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
} Deque;

void criarDeque(Deque* d) {
    d->head = (No*) malloc(sizeof(No));
    d->tail = (No*) malloc(sizeof(No));
    d->head->next = d->tail;
    d->tail->prev = d->head;
}

int isEmpty(Deque* d) {
    return d->head->next == d->tail;
}

void popFront(Deque* d); // Prototipo

void destruirDeque(Deque* d) {
    while (!isEmpty(d)) popFront(d);
    free(d->head);
    free(d->tail);
}

void pushFront(Deque* d, int val) {
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = val;
    
    No* temp = d->head->next;
    d->head->next = novo;
    novo->prev = d->head;
    novo->next = temp;
    temp->prev = novo;
}

void pushBack(Deque* d, int val) {
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = val;

    No* temp = d->tail->prev;
    d->tail->prev = novo;
    novo->next = d->tail;
    novo->prev = temp;
    temp->next = novo;
}

void popFront(Deque* d) {
    if (isEmpty(d)) return;
    
    No* remover = d->head->next;
    No* novoPrimeiro = remover->next;
    
    d->head->next = novoPrimeiro;
    novoPrimeiro->prev = d->head;
    
    free(remover);
}

void popBack(Deque* d) {
    if (isEmpty(d)) return;

    No* remover = d->tail->prev;
    No* novoUltimo = remover->prev;

    d->tail->prev = novoUltimo;
    novoUltimo->next = d->tail;

    free(remover);
}

void printDeque(Deque* d) {
    No* atual = d->head->next;
    printf("Deque: ");
    while (atual != d->tail) {
        printf("[%d] ", atual->valor);
        atual = atual->next;
    }
    printf("\n");
}

int main() {
    Deque d;
    criarDeque(&d);

    printf("--- Teste Deque ---\n");
    // Inserindo 1, 2, 3 na frente (ordem final: 3, 2, 1)
    pushFront(&d, 1);
    pushFront(&d, 2);
    pushFront(&d, 3);

    // Inserindo 4, 5 atras
    pushBack(&d, 4);
    pushBack(&d, 5);

    printf("Apos insercoes: ");
    printDeque(&d);

    popFront(&d); // Tira o 3
    popBack(&d);  // Tira o 5

    printf("Apos remocoes: ");
    printDeque(&d);

    destruirDeque(&d);
    return 0;
}