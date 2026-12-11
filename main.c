/*
 * main.c - Programa de demonstracao do TAD Union-Find
 *
 * Estrutura de Dados I (2026.2) - Projeto Final (3a avaliacao)
 *
 * Le uma sequencia de ligacoes entre elementos e, apos cada uma, informa
 * quantos grupos existem. Ao final, responde consultas do tipo
 * "os elementos a e b estao ligados?".
 *
 * Formato da entrada (ver README.md):
 *   N M          -> numero de elementos (0..N-1) e numero de ligacoes
 *   a b          -> M linhas, uma ligacao por linha
 *   Q            -> numero de consultas
 *   x y          -> Q linhas, uma consulta por linha
 *
 * Uso:
 *   ./unionfind [-v] [arquivo_de_entrada]
 *   Sem arquivo, le da entrada padrao. Com -v (verboso), mostra o vetor
 *   de pais e tamanhos depois de cada ligacao.
 */

#include <stdio.h>
#include <string.h>
#include "unionfind.h"

static int le_inteiro(FILE *f, int *x) {
    return fscanf(f, "%d", x) == 1;
}

int main(int argc, char *argv[]) {
    int verboso = 0;
    const char *caminho = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0)
            verboso = 1;
        else
            caminho = argv[i];
    }

    FILE *entrada = stdin;
    if (caminho != NULL) {
        entrada = fopen(caminho, "r");
        if (entrada == NULL) {
            fprintf(stderr, "Erro: nao foi possivel abrir '%s'.\n", caminho);
            return 1;
        }
    }

    int n, m;
    if (!le_inteiro(entrada, &n) || !le_inteiro(entrada, &m) || n <= 0 || m < 0) {
        fprintf(stderr, "Erro: a primeira linha deve ter N (> 0) e M (>= 0).\n");
        if (entrada != stdin) fclose(entrada);
        return 1;
    }

    UnionFind *uf = uf_cria(n);
    if (uf == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente.\n");
        if (entrada != stdin) fclose(entrada);
        return 1;
    }

    printf("=== Union-Find com %d elementos (0 a %d) ===\n", n, n - 1);
    printf("Grupos iniciais: %d\n", uf_num_grupos(uf));
    if (verboso)
        uf_imprime_vetor(uf);

    /* ---------- Ligacoes ---------- */
    printf("\n--- Ligacoes ---\n");
    for (int i = 1; i <= m; i++) {
        int a, b;
        if (!le_inteiro(entrada, &a) || !le_inteiro(entrada, &b)) {
            fprintf(stderr, "Erro: esperava %d ligacoes, mas a entrada acabou na %d.\n", m, i);
            uf_libera(uf);
            if (entrada != stdin) fclose(entrada);
            return 1;
        }

        int r = uf_union(uf, a, b);
        if (r == -1)
            printf("Ligacao %d: %d-%d -> ignorada (elemento invalido). Grupos: %d\n",
                   i, a, b, uf_num_grupos(uf));
        else if (r == 0)
            printf("Ligacao %d: %d-%d -> ja estavam no mesmo grupo. Grupos: %d\n",
                   i, a, b, uf_num_grupos(uf));
        else
            printf("Ligacao %d: %d-%d -> grupos unidos. Grupos: %d\n",
                   i, a, b, uf_num_grupos(uf));

        if (verboso)
            uf_imprime_vetor(uf);
    }

    printf("\nGrupos finais: %d\n", uf_num_grupos(uf));
    uf_imprime_grupos(uf);

    /* ---------- Consultas ---------- */
    int q;
    if (!le_inteiro(entrada, &q))
        q = 0; /* bloco de consultas e opcional */

    if (q > 0)
        printf("\n--- Consultas ---\n");
    for (int i = 1; i <= q; i++) {
        int x, y;
        if (!le_inteiro(entrada, &x) || !le_inteiro(entrada, &y)) {
            fprintf(stderr, "Erro: esperava %d consultas, mas a entrada acabou na %d.\n", q, i);
            break;
        }
        int r = uf_conectados(uf, x, y);
        if (r == -1)
            printf("%d e %d: consulta invalida (elemento fora de 0..%d)\n", x, y, n - 1);
        else
            printf("%d e %d: %s\n", x, y, r ? "LIGADOS" : "NAO ligados");
    }

    uf_libera(uf);
    if (entrada != stdin)
        fclose(entrada);
    return 0;
}
