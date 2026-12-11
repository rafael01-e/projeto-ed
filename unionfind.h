/*
 * unionfind.h - TAD Union-Find (Conjuntos Disjuntos)
 *
 * Estrutura de Dados I (2026.2) - Projeto Final (3a avaliacao)
 *
 * Mantem uma colecao de N elementos (numerados de 0 a N-1) divididos em
 * grupos disjuntos. Cada grupo e representado como uma arvore dentro de
 * um vetor de pais (floresta). A raiz de cada arvore e o "representante"
 * do grupo.
 *
 * Otimizacoes implementadas:
 *   - Uniao por tamanho: a arvore menor e pendurada na raiz da maior,
 *     o que mantem a altura das arvores em O(log N).
 *   - Compressao de caminho: durante o find, todos os nos visitados
 *     passam a apontar direto para a raiz.
 *
 * Com as duas otimizacoes juntas, cada operacao custa O(alfa(N)) amortizado,
 * onde alfa e a inversa da funcao de Ackermann (na pratica, <= 4).
 */

#ifndef UNIONFIND_H
#define UNIONFIND_H

typedef struct unionfind UnionFind;

/* Cria uma estrutura com n elementos, cada um sozinho no seu proprio grupo.
 * Retorna NULL se n <= 0 ou se faltar memoria. */
UnionFind *uf_cria(int n);

/* Libera toda a memoria da estrutura. */
void uf_libera(UnionFind *uf);

/* Retorna o numero de elementos da estrutura. */
int uf_num_elementos(const UnionFind *uf);

/* Retorna 1 se x e um elemento valido (0 <= x < n), 0 caso contrario. */
int uf_valido(const UnionFind *uf, int x);

/* Retorna o representante (raiz) do grupo de x, aplicando compressao de
 * caminho. Retorna -1 se x for invalido. */
int uf_find(UnionFind *uf, int x);

/* Une os grupos de a e b (uniao por tamanho).
 * Retorna  1 se os grupos foram unidos,
 *          0 se a e b ja estavam no mesmo grupo,
 *         -1 se a ou b forem invalidos. */
int uf_union(UnionFind *uf, int a, int b);

/* Retorna 1 se a e b estao no mesmo grupo, 0 se nao estao,
 * -1 se a ou b forem invalidos. */
int uf_conectados(UnionFind *uf, int a, int b);

/* Retorna quantos grupos existem no momento. */
int uf_num_grupos(const UnionFind *uf);

/* Retorna o tamanho do grupo que contem x, ou -1 se x for invalido. */
int uf_tamanho_grupo(UnionFind *uf, int x);

/* Imprime o vetor de pais e o tamanho de cada raiz (util para acompanhar
 * o funcionamento passo a passo). */
void uf_imprime_vetor(const UnionFind *uf);

/* Imprime todos os grupos atuais, com os elementos de cada um. */
void uf_imprime_grupos(UnionFind *uf);

#endif /* UNIONFIND_H */
