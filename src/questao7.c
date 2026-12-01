// Questao 7 - Municipio com mais vizinhos (maior grau) em cada UF
// Grafo com TODOS os municipios do Brasil: aresta entre cidades a no maximo 15 km
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846
#define ARQUIVO "dados/municipios.csv"
#define MAX_MUNICIPIOS 6000
#define LIMITE_KM 15.0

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
        printf("Erro: rode antes ./build/baixar_dados (Brasil inteiro)\n");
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

int main(void) {
    static Cidade cidades[MAX_MUNICIPIOS];
    static int graus[MAX_MUNICIPIOS];
    const char *ufs[] = {"AC", "AL", "AM", "AP", "BA", "CE", "DF", "ES", "GO",
                         "MA", "MG", "MS", "MT", "PA", "PB", "PE", "PI", "PR",
                         "RJ", "RN", "RO", "RR", "RS", "SC", "SE", "SP", "TO"};

    // Carrega o Brasil inteiro
    int n = carregar(cidades, "AC AL AM AP BA CE DF ES GO MA MG MS MT PA PB PE PI PR "
                              "RJ RN RO RR RS SC SE SP TO");
    if (n == 0) return 1;

    // Monta o grafo com arestas de ate 15 km (sem limitar ao mesmo estado)
    Grafo *g = montarGrafo(cidades, n, LIMITE_KM);
    printf("=== Questao 7: municipio com mais vizinhos por UF (ate %.0f km) ===\n", LIMITE_KM);
    printf("Grafo do Brasil: %d vertices, %d arestas\n\n", g->numVertices, g->numArestas);

    // Calcula o grau de cada municipio
    for (int i = 0; i < n; i++) graus[i] = grau(g, i);

    printf("UF | Municipio                          | Codigo  | Vizinhos | Outra UF\n");
    for (int u = 0; u < 27; u++) {
        // 1a passada: maior grau da UF
        int maior = -1, qtd = 0;
        for (int i = 0; i < n; i++) {
            if (strcmp(cidades[i].uf, ufs[u]) == 0) {
                qtd++;
                if (graus[i] > maior) maior = graus[i];
            }
        }
        if (qtd == 0) continue;

        // 2a passada: mostra todos com o maior grau (empates)
        for (int i = 0; i < n; i++) {
            if (strcmp(cidades[i].uf, ufs[u]) == 0 && graus[i] == maior) {
                printf("%s | %-34s | %d | %8d | %8d\n", ufs[u], cidades[i].nome,
                       cidades[i].codigo, graus[i], vizinhosOutraUF(g, cidades, i));
            }
        }
    }

    liberarGrafo(g);
    return 0;
}