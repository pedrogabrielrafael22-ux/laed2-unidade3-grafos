// caixeiro.c - implementacao das funcoes de caixeiro.h
#include <stdio.h>
#include <stdlib.h>
#include <float.h>

#include "caixeiro.h"

// Monta a matriz de distancias n x n (vetor 1D: d[i * n + j])
static double *matrizDistancias(Cidade *cidades, int n) {
    double *d = malloc((size_t)n * n * sizeof(double));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i * n + j] = distancia(&cidades[i], &cidades[j]);
    return d;
}

// Soma dos trechos do ciclo (o ultimo volta ao inicio)
static double custoRota(double *d, int n, int *rota) {
    double total = 0;
    for (int i = 0; i < n; i++) total += d[rota[i] * n + rota[(i + 1) % n]];
    return total;
}

// Heuristica gulosa: sempre vai para a cidade nao visitada mais proxima
double caixeiroGuloso(Cidade *cidades, int n, int *rota) {
    double *d = matrizDistancias(cidades, n);
    int *visitado = calloc(n, sizeof(int));
    rota[0] = 0;
    visitado[0] = 1;
    for (int i = 1; i < n; i++) {
        int atual = rota[i - 1], melhor = -1;
        for (int j = 0; j < n; j++) {
            if (!visitado[j] && (melhor == -1 || d[atual * n + j] < d[atual * n + melhor])) {
                melhor = j;
            }
        }
        rota[i] = melhor;
        visitado[melhor] = 1;
    }
    double total = custoRota(d, n, rota);
    free(visitado);
    free(d);
    return total;
}

// Held-Karp (exato). A cidade 0 e fixa; as outras n-1 viram bits de uma mascara.
// custo[mascara][j] = menor caminho saindo da cidade 0, visitando as cidades da mascara,
// terminando em j. Transicao: custo[mascara + k][k] = custo[mascara][j] + dist[j][k]
double caixeiroOtimo(Cidade *cidades, int n, int *rota) {
    if (n > MAX_CAIXEIRO) {
        printf("Erro: no maximo %d cidades no Held-Karp.\n", MAX_CAIXEIRO);
        return -1;
    }
    if (n == 1) { rota[0] = 0; return 0; }

    double *d = matrizDistancias(cidades, n);
    int M = n - 1;                      // cidades alem da inicial
    int TOTAL = 1 << M;                 // 2^M subconjuntos
    double *custo = malloc((size_t)TOTAL * M * sizeof(double));
    signed char *anterior = malloc((size_t)TOTAL * M);

    for (long i = 0; i < (long)TOTAL * M; i++) custo[i] = DBL_MAX;

    // Caso base: cidade 0 -> j direto
    for (int j = 0; j < M; j++) {
        custo[(long)(1 << j) * M + j] = d[0 * n + (j + 1)];
        anterior[(long)(1 << j) * M + j] = -1;
    }

    // Estende cada caminho para uma cidade ainda nao visitada
    for (int mascara = 1; mascara < TOTAL; mascara++) {
        for (int j = 0; j < M; j++) {
            double atual = custo[(long)mascara * M + j];
            if (!(mascara & (1 << j)) || atual == DBL_MAX) continue;
            for (int k = 0; k < M; k++) {
                if (mascara & (1 << k)) continue;
                int nova = mascara | (1 << k);
                double c = atual + d[(j + 1) * n + (k + 1)];
                if (c < custo[(long)nova * M + k]) {
                    custo[(long)nova * M + k] = c;
                    anterior[(long)nova * M + k] = (signed char)j;
                }
            }
        }
    }

    // Fecha o ciclo voltando para a cidade 0
    int cheia = TOTAL - 1, ultimo = -1;
    double melhor = DBL_MAX;
    for (int j = 0; j < M; j++) {
        double c = custo[(long)cheia * M + j] + d[(j + 1) * n + 0];
        if (c < melhor) {
            melhor = c;
            ultimo = j;
        }
    }

    // Reconstroi a ordem de tras para frente
    rota[0] = 0;
    int mascara = cheia, j = ultimo;
    for (int pos = n - 1; pos >= 1; pos--) {
        rota[pos] = j + 1;
        int prev = anterior[(long)mascara * M + j];
        mascara &= ~(1 << j);
        j = prev;
    }

    free(custo);
    free(anterior);
    free(d);
    return melhor;
}

// Mostra a rota trecho a trecho
void imprimirRota(Cidade *cidades, int n, int *rota) {
    double acumulado = 0;
    for (int i = 0; i < n; i++) {
        int a = rota[i], b = rota[(i + 1) % n];
        double t = distancia(&cidades[a], &cidades[b]);
        acumulado += t;
        printf("  %2d. %-22s -> %-22s %7.2f km  (acumulado %8.2f km)\n",
               i + 1, cidades[a].nome, cidades[b].nome, t, acumulado);
    }
    printf("  Total: %.2f km\n", acumulado);
}
