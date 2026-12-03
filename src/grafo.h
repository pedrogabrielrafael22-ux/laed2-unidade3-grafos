// grafo.h - grafo nao direcionado (lista de adjacencia) e algoritmos: BFS, DFS, Dijkstra, grau
#ifndef GRAFO_H
#define GRAFO_H

#include <float.h>
#include "municipios.h"

#define INFINITO DBL_MAX

// No da lista de adjacencia (uma aresta)
typedef struct Aresta {
    int destino;
    double peso;
    struct Aresta *prox;
} Aresta;

// Grafo: vetor de listas de adjacencia
typedef struct {
    int numVertices;
    int numArestas;
    Aresta **adj;
} Grafo;

// ---------- Construcao ----------
Grafo *criarGrafo(int n);                                    // grafo vazio com n vertices
void inserirAresta(Grafo *g, int u, int v, double peso);     // aresta nao direcionada
Grafo *montarGrafo(Cidade *cidades, int n, double limite);   // liga pares com distancia <= limite
void liberarGrafo(Grafo *g);

// ---------- Buscas (pai[v] = de onde chegamos em v; -1 = nao alcancado) ----------
int bfs(Grafo *g, int origem, int *pai);                     // retorna quantos alcancou
void dfs(Grafo *g, int origem, int *pai);
void dijkstra(Grafo *g, int origem, double *dist, int *pai); // dist[v] = menor distancia

// Menor limite de aresta que liga origem e destino (grafo completo, custo = maior trecho)
double limiteMinimo(Cidade *cidades, int n, int origem, int destino);

// ---------- Grau ----------
int grau(Grafo *g, int v);                                   // quantidade de vizinhos
int vizinhosOutraUF(Grafo *g, Cidade *cidades, int v);       // vizinhos de outra UF

// ---------- Saida ----------
// Mostra o caminho origem -> destino usando pai[], com o trecho de cada passo.
// Retorna a distancia somada (ou -1 se nao houver caminho).
double imprimirCaminho(Cidade *cidades, int *pai, int destino);
void imprimirVizinhos(Grafo *g, Cidade *cidades, int v);

#endif
