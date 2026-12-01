// Questao 6 - Menor rota entre Pau dos Ferros e Joao Pessoa (Dijkstra)
// Grafo com RN, CE e PB: aresta entre cidades a no maximo 30 km
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846
#define ARQUIVO "dados/municipios.csv"
#define MAX_MUNICIPIOS 6000
#define PAU_DOS_FERROS 2409407
#define JOAO_PESSOA 2507507
#define LIMITE_KM 30.0
#define INFINITO DBL_MAX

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
// (Dijkstra no grafo completo, trocando "soma" por "maior trecho")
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
            double d = haversine(cidades[u].lat, cidades[u].lon, cidades[v].lat, cidades[v].lon);
            double maior = d > gargalo[u] ? d : gargalo[u];
            if (maior < gargalo[v]) gargalo[v] = maior;
        }
    }
    double r = gargalo[destino];
    free(gargalo);
    free(fechado);
    return r;
}

int main(void) {
    static Cidade cidades[MAX_MUNICIPIOS];
    static double dist[MAX_MUNICIPIOS];
    static int pai[MAX_MUNICIPIOS];
    static int caminho[MAX_MUNICIPIOS];

    // Carrega RN, CE e PB
    int n = carregar(cidades, "RN CE PB");
    if (n == 0) return 1;

    int origem = buscar(cidades, n, PAU_DOS_FERROS);
    int destino = buscar(cidades, n, JOAO_PESSOA);
    if (origem == -1 || destino == -1) {
        printf("Pau dos Ferros ou Joao Pessoa nao encontrada.\n");
        return 1;
    }

    // Monta o grafo com arestas de ate 30 km (inclusive entre estados)
    Grafo *g = montarGrafo(cidades, n, LIMITE_KM);
    printf("=== Questao 6: menor rota Pau dos Ferros -> Joao Pessoa (Dijkstra, ate %.0f km) ===\n",
           LIMITE_KM);
    printf("Grafo RN+CE+PB: %d vertices, %d arestas\n\n", g->numVertices, g->numArestas);

    // Roda o Dijkstra saindo de Pau dos Ferros
    dijkstra(g, origem, dist, pai);

    if (dist[destino] == INFINITO) {
        printf("NAO existe caminho com arestas de ate %.0f km.\n", LIMITE_KM);
    } else {
        // Refaz o caminho de tras para frente usando pai[]
        int tam = 0;
        for (int v = destino; v != -1; v = pai[v]) caminho[tam++] = v;

        printf(" #  | Municipio                    | UF |   Trecho   | Acumulado\n");
        for (int i = tam - 1; i >= 0; i--) {
            int v = caminho[i];
            double trecho = (i == tam - 1) ? 0 : dist[v] - dist[caminho[i + 1]];
            printf("%3d | %-28s | %s | %7.2f km | %7.2f km\n",
                   tam - i, cidades[v].nome, cidades[v].uf, trecho, dist[v]);
        }
        printf("\nDistancia total: %.2f km em %d trechos.\n", dist[destino], tam - 1);
    }

    // Menor limite que ainda permitiria a rota
    printf("Menor limite de aresta que liga as duas cidades: %.2f km\n",
           limiteMinimo(cidades, n, origem, destino));

    liberarGrafo(g);
    return 0;
}