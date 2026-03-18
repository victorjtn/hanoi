#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Estrutura da pilha
typedef struct {
    int dados[MAX];
    int topo;
} Pilha;

void inicializar(Pilha *p) {
    p->topo = -1;
}

void push(Pilha *p, int disco) {
    p->dados[++p->topo] = disco;
}

int pop(Pilha *p) {
    return p->dados[p->topo--];
}

int topo(Pilha *p) {
    return p->dados[p->topo];
}

int vazia(Pilha *p) {
    return p->topo == -1;
}

int count = 0;

// As 3 pilhas representando os pinos
Pilha ini, aux, fin;

void tdh(int n, Pilha *origem, Pilha *auxiliar, Pilha *destino,
         char ini_nome, char aux_nome, char fin_nome) {
    if (n <= 1) {
        int disco = pop(origem);
        push(destino, disco);
        printf("Move o disco %d do pino %c para o %c\n", disco, ini_nome, fin_nome);
        count++;
        return;
    }

    tdh(n - 1, origem, destino, auxiliar, ini_nome, fin_nome, aux_nome);

    int disco = pop(origem);
    push(destino, disco);
    printf("Move o disco %d do pino %c para o %c\n", disco, ini_nome, fin_nome);
    count++;

    tdh(n - 1, auxiliar, origem, destino, aux_nome, ini_nome, fin_nome);
}

int main() {
    int n;
    printf("Digitar a quantidade de discos da Torre\n");
    scanf("%d", &n);

    inicializar(&ini);
    inicializar(&aux);
    inicializar(&fin);

    // Empilha os discos do maior para o menor no pino inicial
    for (int i = n; i >= 1; i--) {
        push(&ini, i);
    }

    tdh(n, &ini, &aux, &fin, 'I', 'A', 'F');

    printf("A quantidade de movimentos necessarios foi: %d \n", count);
    return 0;
}