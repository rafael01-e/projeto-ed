/*
 * unionfind.c - Implementacao do TAD Union-Find (Conjuntos Disjuntos)
 *
 * Estrutura de Dados I (2026.2) - Projeto Final (3a avaliacao)
 */

#include <stdio.h>
#include <stdlib.h>
#include "unionfind.h"

struct unionfind {
    int n;          /* numero de elementos                                   */
    int grupos;     /* numero de grupos (arvores) no momento                 */
    int *pai;       /* pai[x] = pai de x na arvore; se pai[x] == x, x e raiz */
    int *tamanho;   /* tamanho[r] = numero de elementos da arvore de raiz r
                       (so e significativo quando r e raiz)                  */
};

UnionFind *uf_cria(int n) {
    if (n <= 0)
        return NULL;

    UnionFind *uf = malloc(sizeof(UnionFind));
    if (uf == NULL)
        return NULL;

    uf->pai = malloc(n * sizeof(int));
    uf->tamanho = malloc(n * sizeof(int));
    if (uf->pai == NULL || uf->tamanho == NULL) {
        free(uf->pai);
        free(uf->tamanho);
        free(uf);
        return NULL;
    }

    /* No inicio, cada elemento e a raiz do seu proprio grupo de tamanho 1. */
    for (int i = 0; i < n; i++) {
        uf->pai[i] = i;
        uf->tamanho[i] = 1;
    }
    uf->n = n;
    uf->grupos = n;
    return uf;
}

void uf_libera(UnionFind *uf) {
    if (uf == NULL)
        return;
    free(uf->pai);
    free(uf->tamanho);
    free(uf);
}

int uf_num_elementos(const UnionFind *uf) {
    return uf == NULL ? 0 : uf->n;
}

int uf_valido(const UnionFind *uf, int x) {
    return uf != NULL && x >= 0 && x < uf->n;
}

int uf_find(UnionFind *uf, int x) {
    if (!uf_valido(uf, x))
        return -1;

    /* 1a passada: sobe pelos pais ate achar a raiz. */
    int raiz = x;
    while (uf->pai[raiz] != raiz)
        raiz = uf->pai[raiz];

    /* 2a passada (compressao de caminho): faz cada no do caminho
     * apontar direto para a raiz, achatando a arvore. */
    while (uf->pai[x] != raiz) {
        int proximo = uf->pai[x];
        uf->pai[x] = raiz;
        x = proximo;
    }
    return raiz;
}

int uf_union(UnionFind *uf, int a, int b) {
    if (!uf_valido(uf, a) || !uf_valido(uf, b))
        return -1;

    int ra = uf_find(uf, a);
    int rb = uf_find(uf, b);
    if (ra == rb)
        return 0; /* ja estao no mesmo grupo */

    /* Uniao por tamanho: a raiz da arvore menor passa a apontar
     * para a raiz da maior. Em caso de empate, rb vai para baixo de ra. */
    if (uf->tamanho[ra] < uf->tamanho[rb]) {
        int tmp = ra;
        ra = rb;
        rb = tmp;
    }
    uf->pai[rb] = ra;
    uf->tamanho[ra] += uf->tamanho[rb];
    uf->grupos--;
    return 1;
}

int uf_conectados(UnionFind *uf, int a, int b) {
    if (!uf_valido(uf, a) || !uf_valido(uf, b))
        return -1;
    return uf_find(uf, a) == uf_find(uf, b);
}

int uf_num_grupos(const UnionFind *uf) {
    return uf == NULL ? 0 : uf->grupos;
}

int uf_tamanho_grupo(UnionFind *uf, int x) {
    int r = uf_find(uf, x);
    return r < 0 ? -1 : uf->tamanho[r];
}

void uf_imprime_vetor(const UnionFind *uf) {
    if (uf == NULL)
        return;
    printf("  elemento:");
    for (int i = 0; i < uf->n; i++)
        printf(" %3d", i);
    printf("\n  pai:     ");
    for (int i = 0; i < uf->n; i++)
        printf(" %3d", uf->pai[i]);
    printf("\n  tamanho: ");
    for (int i = 0; i < uf->n; i++) {
        if (uf->pai[i] == i)
            printf(" %3d", uf->tamanho[i]);
        else
            printf("   -");
    }
    printf("\n");
}

void uf_imprime_grupos(UnionFind *uf) {
    if (uf == NULL)
        return;
    int g = 0;
    /* Para cada raiz r (em ordem crescente), lista os elementos do grupo. */
    for (int r = 0; r < uf->n; r++) {
        if (uf->pai[r] != r)
            continue;
        g++;
        printf("  Grupo %d (%d elemento%s): {", g, uf->tamanho[r],
               uf->tamanho[r] == 1 ? "" : "s");
        int primeiro = 1;
        for (int x = 0; x < uf->n; x++) {
            if (uf_find(uf, x) == r) {
                printf(primeiro ? "%d" : ", %d", x);
                primeiro = 0;
            }
        }
        printf("}\n");
    }
}
