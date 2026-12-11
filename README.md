# Union-Find (Conjuntos Disjuntos) em C

Projeto Final de **Estrutura de Dados I (2026.2)**, terceira avaliação.
UFPB, Prof. Daniel Faustino Lacerda de Souza.

| | |
|---|---|
| **Aluno** | Rafael Ferreira Vasconcelos |
| **Matrícula** | `PREENCHER_MATRICULA` |
| **Algoritmo escolhido** | Algoritmo 16: Union-Find (conjuntos disjuntos) |
| **Vídeo** | `PREENCHER_LINK_DO_VIDEO` |

## O que o programa faz

O programa lê uma sequência de ligações entre elementos. Depois de cada ligação, ele mostra quantos grupos existem. No final, ele lista os grupos e responde consultas do tipo "os elementos `a` e `b` estão ligados?".

A estrutura é um **TAD** (`unionfind.h` com a interface, `unionfind.c` com a implementação). Ela guarda os grupos como uma floresta num vetor de pais e usa duas otimizações:

- **União por tamanho:** a árvore menor é pendurada na raiz da maior.
- **Compressão de caminho:** no `find`, todos os nós do caminho passam a apontar direto para a raiz.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `unionfind.h` | Interface do TAD (tipos e protótipos) |
| `unionfind.c` | Implementação do TAD |
| `main.c` | Programa que lê a entrada, faz as ligações e responde as consultas |
| `Makefile` | Compilação |
| `exemplos/` | Arquivos de entrada de exemplo |

## Como compilar

```bash
gcc -Wall -std=c99 -o unionfind main.c unionfind.c
```

Também dá para compilar com o Makefile:

```bash
make
```

## Como executar

Lendo de um arquivo:

```bash
./unionfind exemplos/entrada1.txt
```

Lendo da entrada padrão (digitando ou redirecionando):

```bash
./unionfind < exemplos/entrada1.txt
```

Com a opção `-v` (modo verboso), o programa mostra também o vetor de pais e o tamanho de cada raiz depois de cada ligação. É útil para acompanhar o algoritmo passo a passo:

```bash
./unionfind -v exemplos/entrada1.txt
```

No Windows, o executável é `unionfind.exe`.

## Formato da entrada

```
N M
a1 b1
a2 b2
...          (M linhas de ligações)
Q
x1 y1
x2 y2
...          (Q linhas de consultas)
```

- `N`: número de elementos. Os elementos são numerados de `0` a `N-1`.
- `M`: número de ligações. Cada uma das `M` linhas seguintes tem dois elementos `a b` que passam a estar ligados.
- `Q`: número de consultas. Cada uma das `Q` linhas seguintes tem dois elementos `x y`, e o programa responde se eles estão ligados.

Os números podem estar separados por espaços ou quebras de linha. O bloco de consultas é opcional: se a entrada acabar depois das ligações, o programa só mostra os grupos. Ligações ou consultas com elementos fora de `0..N-1` são indicadas como inválidas e ignoradas.

## Exemplo

Entrada (`exemplos/entrada1.txt`):

```
8 7
0 1
2 3
1 3
4 5
6 7
0 2
5 6
4
0 3
4 7
0 4
2 1
```

Saída esperada:

```
=== Union-Find com 8 elementos (0 a 7) ===
Grupos iniciais: 8

--- Ligacoes ---
Ligacao 1: 0-1 -> grupos unidos. Grupos: 7
Ligacao 2: 2-3 -> grupos unidos. Grupos: 6
Ligacao 3: 1-3 -> grupos unidos. Grupos: 5
Ligacao 4: 4-5 -> grupos unidos. Grupos: 4
Ligacao 5: 6-7 -> grupos unidos. Grupos: 3
Ligacao 6: 0-2 -> ja estavam no mesmo grupo. Grupos: 3
Ligacao 7: 5-6 -> grupos unidos. Grupos: 2

Grupos finais: 2
  Grupo 1 (4 elementos): {0, 1, 2, 3}
  Grupo 2 (4 elementos): {4, 5, 6, 7}

--- Consultas ---
0 e 3: LIGADOS
4 e 7: LIGADOS
0 e 4: NAO ligados
2 e 1: LIGADOS
```

Um segundo exemplo, com 10 elementos, está em `exemplos/entrada2.txt`.

## Complexidade

| Operação | Custo |
|---|---|
| `uf_cria` | O(N) |
| `uf_find`, `uf_union`, `uf_conectados` | O(α(N)) amortizado |
| `uf_num_grupos` | O(1) |
| Programa inteiro (M ligações + Q consultas) | O(N + (M + Q)·α(N)) |

α(N) é a inversa da função de Ackermann. Ela cresce tão devagar que, para qualquer N usado na prática, vale no máximo 4. Ou seja, as operações são praticamente constantes.

- Só com a união por tamanho, a altura de cada árvore fica em no máximo log₂ N: um elemento só desce um nível quando o grupo dele pelo menos dobra de tamanho.
- A compressão de caminho, somada à união por tamanho, reduz o custo amortizado para O(α(N)).

## Referências

- Sedgewick, R.; Wayne, K. *Algorithms*, 4ª ed., seção 1.5 (Union-Find).
- cp-algorithms: Disjoint Set Union.
