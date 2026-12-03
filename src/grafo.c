// grafo.c - implementacao das funcoes de grafo.h
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grafo.h"

// ===================== Construcao =====================

// Cria grafo vazio com n vertices
Grafo *criarGrafo(int n) {
    Grafo *g = malloc(sizeof(Grafo));
    g->numVertices = n;
    g->numArestas = 0;
    g->adj = calloc(n, sizeof(Aresta *));   // todas as listas comecam vazias (NULL)
    return g;
}

// Insere v no inicio da lista de u
static void inserirNaLista(Grafo *g, int u, int v, double peso) {
    Aresta *a = malloc(sizeof(Aresta));
    a->destino = v;
    a->peso = peso;
    a->prox = g->adj[u];
    g->adj[u] = a;
}

// Aresta nao direcionada: entra na lista de u e na de v
void inserirAresta(Grafo *g, int u, int v, double peso) {
    inserirNaLista(g, u, v, peso);
    inserirNaLista(g, v, u, peso);
    g->numArestas++;
}

// Liga todo par de cidades com distancia <= limite
Grafo *montarGrafo(Cidade *cidades, int n, double limite) {
    Grafo *g = criarGrafo(n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double d = distancia(&cidades[i], &cidades[j]);
            if (d <= limite) inserirAresta(g, i, j, d);
        }
    }
    return g;
}

// Libera a memoria do grafo
void liberarGrafo(Grafo *g) {
    for (int i = 0; i < g->numVertices; i++) {
        Aresta *a = g->adj[i];
        while (a != NULL) {
            Aresta *prox = a->prox;
            free(a);
            a = prox;
        }
    }
    free(g->adj);
    free(g);
}

// ===================== Buscas =====================

// BFS: visita por camadas usando uma fila. Retorna quantos vertices alcancou
int bfs(Grafo *g, int origem, int *pai) {
    int *fila = malloc(g->numVertices * sizeof(int));
    int *visitado = calloc(g->numVertices, sizeof(int));
    int inicio = 0, fim = 0, alcancados = 0;

    for (int i = 0; i < g->numVertices; i++) pai[i] = -1;

    visitado[origem] = 1;
    fila[fim++] = origem;               // enfileira a origem

    while (inicio < fim) {
        int u = fila[inicio++];         // desenfileira
        alcancados++;
        for (Aresta *a = g->adj[u]; a != NULL; a = a->prox) {
            int v = a->destino;
            if (!visitado[v]) {         // vizinho novo: marca e enfileira
                visitado[v] = 1;
                pai[v] = u;
                fila[fim++] = v;
            }
        }
    }
    free(fila);
    free(visitado);
    return alcancados;
}

// Parte recursiva da DFS: vai o mais fundo possivel antes de voltar
static void dfsVisitar(Grafo *g, int u, int *visitado, int *pai) {
    visitado[u] = 1;
    for (Aresta *a = g->adj[u]; a != NULL; a = a->prox) {
        int v = a->destino;
        if (!visitado[v]) {
            pai[v] = u;
            dfsVisitar(g, v, visitado, pai);
        }
    }
}

// DFS a partir de origem
void dfs(Grafo *g, int origem, int *pai) {
    int *visitado = calloc(g->numVertices, sizeof(int));
    for (int i = 0; i < g->numVertices; i++) pai[i] = -1;
    dfsVisitar(g, origem, visitado, pai);
    free(visitado);
}

// Dijkstra: dist[v] = menor distancia da origem ate v; pai[v] = anterior no caminho
void dijkstra(Grafo *g, int origem, double *dist, int *pai) {
    int n = g->numVertices;
    int *fechado = calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        dist[i] = INFINITO;
        pai[i] = -1;
    }
    dist[origem] = 0;

    for (int passo = 0; passo < n; passo++) {
        // Escolhe o vertice aberto com menor distancia
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!fechado[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] == INFINITO) break;   // resto inalcancavel
        fechado[u] = 1;

        // Relaxa as arestas de u
        for (Aresta *a = g->adj[u]; a != NULL; a = a->prox) {
            int v = a->destino;
            if (!fechado[v] && dist[u] + a->peso < dist[v]) {
                dist[v] = dist[u] + a->peso;
                pai[v] = u;
            }
        }
    }
    free(fechado);
}

// Menor limite que liga origem e destino: caminho cujo MAIOR trecho e o menor possivel
double limiteMinimo(Cidade *cidades, int n, int origem, int destino) {
    double *gargalo = malloc(n * sizeof(double));
    int *fechado = calloc(n, sizeof(int));
    for (int i = 0; i < n; i++) gargalo[i] = INFINITO;
    gargalo[origem] = 0;

    for (int passo = 0; passo < n; passo++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!fechado[i] && (u == -1 || gargalo[i] < gargalo[u])) u = i;
        }
        if (u == destino) break;
        fechado[u] = 1;
        for (int v = 0; v < n; v++) {
            if (fechado[v]) continue;
            double d = distancia(&cidades[u], &cidades[v]);
            double maior = d > gargalo[u] ? d : gargalo[u];
            if (maior < gargalo[v]) gargalo[v] = maior;
        }
    }
    double r = gargalo[destino];
    free(gargalo);
    free(fechado);
    return r;
}

// ===================== Grau =====================

// Grau = quantidade de vizinhos (tamanho da lista de adjacencia)
int grau(Grafo *g, int v) {
    int cont = 0;
    for (Aresta *a = g->adj[v]; a != NULL; a = a->prox) cont++;
    return cont;
}

// Quantos vizinhos de v sao de outra UF
int vizinhosOutraUF(Grafo *g, Cidade *cidades, int v) {
    int cont = 0;
    for (Aresta *a = g->adj[v]; a != NULL; a = a->prox) {
        if (strcmp(cidades[a->destino].uf, cidades[v].uf) != 0) cont++;
    }
    return cont;
}

// ===================== Saida =====================

// Mostra o caminho ate destino (refeito de tras para frente com pai[])
double imprimirCaminho(Cidade *cidades, int *pai, int destino) {
    int *caminho = malloc(MAX_MUNICIPIOS * sizeof(int));
    int tam = 0;
    for (int v = destino; v != -1; v = pai[v]) caminho[tam++] = v;

    if (tam == 1) {              // so o proprio destino: nao foi alcancado (ou origem == destino)
        printf("  %s\n", cidades[destino].nome);
        free(caminho);
        return 0;
    }

    double total = 0;
    printf("  %2d. %s (%s)\n", 1, cidades[caminho[tam - 1]].nome, cidades[caminho[tam - 1]].uf);
    for (int i = tam - 2; i >= 0; i--) {
        double d = distancia(&cidades[caminho[i + 1]], &cidades[caminho[i]]);
        total += d;
        printf("  %2d. %-28s (%s)  +%.2f km\n", tam - i, cidades[caminho[i]].nome,
               cidades[caminho[i]].uf, d);
    }
    printf("  Total: %.2f km em %d trechos\n", total, tam - 1);
    free(caminho);
    return total;
}

// Mostra os vizinhos de v com a distancia
void imprimirVizinhos(Grafo *g, Cidade *cidades, int v) {
    printf("Vizinhos de %s (grau %d):\n", cidades[v].nome, grau(g, v));
    for (Aresta *a = g->adj[v]; a != NULL; a = a->prox) {
        printf("  %-28s (%s)  %.2f km\n", cidades[a->destino].nome,
               cidades[a->destino].uf, a->peso);
    }
}
