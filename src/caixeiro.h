// caixeiro.h - problema do caixeiro viajante sobre um vetor de cidades
// A rota sempre comeca e termina em cidades[0].
#ifndef CAIXEIRO_H
#define CAIXEIRO_H

#include "municipios.h"

#define MAX_CAIXEIRO 20   // Held-Karp usa memoria 2^(n-1) * (n-1): ate 20 cidades (~80 MB)

// Solucao EXATA (Held-Karp, programacao dinamica). rota[] recebe a ordem (n posicoes).
// Retorna a distancia total do ciclo (ou -1 se n > MAX_CAIXEIRO).
double caixeiroOtimo(Cidade *cidades, int n, int *rota);

// Heuristica do vizinho mais proximo (rapida, nao garante o otimo)
double caixeiroGuloso(Cidade *cidades, int n, int *rota);

// Mostra a rota trecho a trecho, voltando ao inicio
void imprimirRota(Cidade *cidades, int n, int *rota);

#endif
