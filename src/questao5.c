// Questao 5 - Existe rota entre Pau dos Ferros e Natal? (BFS)
// Grafo do RN: aresta entre cidades a no maximo 20 km
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846
#define ARQUIVO "dados/municipios.csv"
#define MAX_MUNICIPIOS 6000
#define PAU_DOS_FERROS 2409407
#define NATAL 2408102
#define LIMITE_KM 20.0

// Dados de uma cidade
typedef struct {
    int codigo;
    char nome[128];
    char uf[3];
    double lat, lon;
} Cidade;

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

// Distancia em km entre dois pontos (Haversine)
double haversine(double lat1, double lon1, double lat2, double lon2) {
    double phi1 = lat1 * PI / 180.0;
    double phi2 = lat2 * PI / 180.0;
    double dPhi = (lat2 - lat1) * PI / 180.0;
    double dLambda = (lon2 - lon1) * PI / 180.0;
    double a = sin(dPhi / 2) * sin(dPhi / 2) +
               cos(phi1) * cos(phi2) * sin(dLambda / 2) * sin(dLambda / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return RAIO_TERRA * c;
}

// Le o arquivo e guarda so as UFs pedidas
int carregar(Cidade *cidades, const char *ufs) {
    FILE *f = fopen(ARQUIVO, "r");
    if (f == NULL) {
        printf("Erro: rode antes ./build/baixar_dados RN PB CE\n");
        return 0;
    }
    char linha[512];
    int n = 0;
    while (fgets(linha, sizeof linha, f) && n < MAX_MUNICIPIOS) {
        Cidade c;
        if (sscanf(linha, "%d;%127[^;];%2[^;];%lf;%lf",
                   &c.codigo, c.nome, c.uf, &c.lat, &c.lon) == 5 &&
            strstr(ufs, c.uf) != NULL) {
            cidades[n++] = c;
        }
    }
    fclose(f);
    return n;
}

// Retorna o indice da cidade com esse codigo (ou -1)
int buscar(Cidade *cidades, int n, int codigo) {
    for (int i = 0; i < n; i++) {
        if (cidades[i].codigo == codigo) return i;
    }
    return -1;
}

// Cria grafo vazio com n vertices
Grafo *criarGrafo(int n) {
    Grafo *g = malloc(sizeof(Grafo));
    g->numVertices = n;
    g->numArestas = 0;
    g->adj = calloc(n, sizeof(Aresta *));
    return g;
}

// Insere v no inicio da lista de u
void inserirNaLista(Grafo *g, int u, int v, double peso) {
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
            double d = haversine(cidades[i].lat, cidades[i].lon,
                                 cidades[j].lat, cidades[j].lon);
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

// BFS a partir de origem; pai[v] guarda de onde viemos. Retorna quantos alcancou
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

int main(void) {
    static Cidade cidades[MAX_MUNICIPIOS];
    static int pai[MAX_MUNICIPIOS];
    static int caminho[MAX_MUNICIPIOS];

    // Carrega so o RN
    int n = carregar(cidades, "RN");
    if (n == 0) return 1;

    int origem = buscar(cidades, n, PAU_DOS_FERROS);
    int destino = buscar(cidades, n, NATAL);
    if (origem == -1 || destino == -1) {
        printf("Pau dos Ferros ou Natal nao encontrada.\n");
        return 1;
    }

    // Monta o grafo com arestas de ate 20 km
    Grafo *g = montarGrafo(cidades, n, LIMITE_KM);
    printf("=== Questao 5: rota Pau dos Ferros -> Natal (BFS, ate %.0f km) ===\n", LIMITE_KM);
    printf("Grafo do RN: %d vertices, %d arestas\n\n", g->numVertices, g->numArestas);

    // Roda a BFS saindo de Pau dos Ferros
    int alcancados = bfs(g, origem, pai);
    printf("A BFS alcancou %d de %d municipios.\n\n", alcancados, n);

    if (pai[destino] == -1) {
        // Natal nao foi alcancada
        printf("NAO existe rota: conexoes de ate %.0f km nao sao suficientes\n", LIMITE_KM);
        printf("para ligar Pau dos Ferros a Natal.\n");
    } else {
        // Refaz o caminho de tras para frente usando pai[]
        int tam = 0;
        for (int v = destino; v != -1; v = pai[v]) caminho[tam++] = v;

        printf("Existe rota! Sequencia (%d trechos):\n", tam - 1);
        double total = 0;
        for (int i = tam - 1; i >= 0; i--) {
            if (i == tam - 1) {
                printf("  %2d. %s\n", tam - i, cidades[caminho[i]].nome);
            } else {
                double d = haversine(cidades[caminho[i + 1]].lat, cidades[caminho[i + 1]].lon,
                                     cidades[caminho[i]].lat, cidades[caminho[i]].lon);
                total += d;
                printf("  %2d. %-28s (+%.2f km)\n", tam - i, cidades[caminho[i]].nome, d);
            }
        }
        printf("\nDistancia somada: %.2f km\n", total);
    }

    liberarGrafo(g);
    return 0;
}