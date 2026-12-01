// Questao 8 - Caixeiro viajante: 19 municipios do RN (A ou B), saindo e voltando a Acari
// Grafo completo + solucao exata por programacao dinamica (Held-Karp)
// Gera build/rota_q8.html (mapa) e build/rota_q8.csv (Google My Maps)
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846
#define N 19

// Dados de uma cidade
typedef struct {
    const char *nome;
    int codigo;
    double lat, lon;
} Cidade;

// Tabela do enunciado
Cidade cidades[N] = {
    {"Acari", 2400109, -6.423950, -36.639350},
    {"Assu", 2400208, -5.592250, -37.005600},
    {"Afonso Bezerra", 2400307, -5.484150, -36.650150},
    {"Agua Nova", 2400406, -6.208850, -38.314950},
    {"Alexandria", 2400505, -6.365650, -37.984400},
    {"Almino Afonso", 2400604, -6.156850, -37.748900},
    {"Alto do Rodrigues", 2400703, -5.342750, -36.687700},
    {"Angicos", 2400802, -5.642400, -36.516700},
    {"Antonio Martins", 2400901, -6.213250, -37.920050},
    {"Apodi", 2401008, -5.628800, -37.865950},
    {"Areia Branca", 2401107, -5.021650, -37.004300},
    {"Arez", 2401206, -6.195250, -35.204450},
    {"Baia Formosa", 2401404, -6.419300, -35.047900},
    {"Barauna", 2401453, -5.081900, -37.627650},
    {"Barcelona", 2401503, -5.985350, -35.933300},
    {"Bento Fernandes", 2401602, -5.670900, -35.786900},
    {"Bodo", 2401651, -5.954100, -36.440700},
    {"Bom Jesus", 2401701, -6.005900, -35.593800},
    {"Brejinho", 2401800, -6.215850, -35.387900},
};

// Matriz de adjacencia do grafo completo (pesos = distancias)
double dist[N][N];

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

// Soma dos trechos de um ciclo (volta ao inicio no final)
double custoRota(int *rota) {
    double total = 0;
    for (int i = 0; i < N; i++) total += dist[rota[i]][rota[(i + 1) % N]];
    return total;
}

// Heuristica gulosa: sempre vai para a cidade nao visitada mais proxima
double vizinhoMaisProximo(int *rota) {
    int visitado[N] = {0};
    rota[0] = 0;
    visitado[0] = 1;
    for (int i = 1; i < N; i++) {
        int atual = rota[i - 1], melhor = -1;
        for (int j = 0; j < N; j++) {
            if (!visitado[j] && (melhor == -1 || dist[atual][j] < dist[atual][melhor])) {
                melhor = j;
            }
        }
        rota[i] = melhor;
        visitado[melhor] = 1;
    }
    return custoRota(rota);
}

// Held-Karp (exato). Acari (0) e fixa; as outras 18 viram bits de uma mascara.
// custo[mascara][j] = menor caminho saindo de Acari, visitando as cidades da mascara,
// terminando em j. Transicao: custo[mascara + k][k] = custo[mascara][j] + dist[j][k]
double heldKarp(int *rota) {
    int M = N - 1;              // 18 cidades alem de Acari
    int TOTAL = 1 << M;         // 2^18 subconjuntos
    double *custo = malloc((size_t)TOTAL * M * sizeof(double));
    signed char *anterior = malloc((size_t)TOTAL * M);

    for (long i = 0; i < (long)TOTAL * M; i++) custo[i] = DBL_MAX;

    // Caso base: Acari -> j direto
    for (int j = 0; j < M; j++) {
        custo[(1 << j) * M + j] = dist[0][j + 1];
        anterior[(1 << j) * M + j] = -1;
    }

    // Estende cada caminho para uma cidade ainda nao visitada
    for (int mascara = 1; mascara < TOTAL; mascara++) {
        for (int j = 0; j < M; j++) {
            double atual = custo[(long)mascara * M + j];
            if (!(mascara & (1 << j)) || atual == DBL_MAX) continue;
            for (int k = 0; k < M; k++) {
                if (mascara & (1 << k)) continue;
                int nova = mascara | (1 << k);
                double c = atual + dist[j + 1][k + 1];
                if (c < custo[(long)nova * M + k]) {
                    custo[(long)nova * M + k] = c;
                    anterior[(long)nova * M + k] = j;
                }
            }
        }
    }

    // Fecha o ciclo voltando para Acari
    int cheia = TOTAL - 1, ultimo = -1;
    double melhor = DBL_MAX;
    for (int j = 0; j < M; j++) {
        double c = custo[(long)cheia * M + j] + dist[j + 1][0];
        if (c < melhor) {
            melhor = c;
            ultimo = j;
        }
    }

    // Reconstroi a ordem de tras para frente
    rota[0] = 0;
    int mascara = cheia, j = ultimo;
    for (int pos = N - 1; pos >= 1; pos--) {
        rota[pos] = j + 1;
        int prev = anterior[(long)mascara * M + j];
        mascara &= ~(1 << j);
        j = prev;
    }

    free(custo);
    free(anterior);
    return melhor;
}

// Mostra a rota trecho a trecho
void mostrarRota(const char *titulo, int *rota, double total) {
    printf("\n--- %s ---\n", titulo);
    printf(" #  | De                   -> Para                 |   Trecho  | Acumulado\n");
    double acumulado = 0;
    for (int i = 0; i < N; i++) {
        int a = rota[i], b = rota[(i + 1) % N];
        acumulado += dist[a][b];
        printf("%3d | %-20s -> %-20s | %6.2f km | %7.2f km\n",
               i + 1, cidades[a].nome, cidades[b].nome, dist[a][b], acumulado);
    }
    printf("Distancia total: %.2f km\n", total);
}

// Gera o mapa HTML (abre no navegador) e o CSV (importa no Google My Maps)
void gerarMapa(int *rota) {
    FILE *csv = fopen("build/rota_q8.csv", "w");
    FILE *html = fopen("build/rota_q8.html", "w");
    if (csv == NULL || html == NULL) {
        printf("Aviso: crie a pasta build/ para gerar o mapa.\n");
        return;
    }
    fprintf(csv, "ordem,nome,latitude,longitude\n");
    fprintf(html,
            "<!DOCTYPE html><html><head><meta charset='utf-8'><title>Questao 8</title>"
            "<link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css'>"
            "<script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script>"
            "<style>html,body,#mapa{height:100%%;margin:0}</style></head><body>"
            "<div id='mapa'></div><script>\nvar pts=[\n");
    for (int i = 0; i <= N; i++) {
        Cidade *c = &cidades[rota[i % N]];
        if (i < N) fprintf(csv, "%d,%s,%.6f,%.6f\n", i + 1, c->nome, c->lat, c->lon);
        fprintf(html, "[%.6f,%.6f,'%d. %s'],\n", c->lat, c->lon, i % N + 1, c->nome);
    }
    fprintf(html,
            "];\nvar m=L.map('mapa');"
            "L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png',"
            "{attribution:'&copy; OpenStreetMap'}).addTo(m);"
            "var linha=L.polyline(pts.map(p=>[p[0],p[1]]),{color:'red'}).addTo(m);"
            "pts.slice(0,-1).forEach(p=>L.marker([p[0],p[1]]).addTo(m)"
            ".bindTooltip(p[2],{permanent:true}));"
            "m.fitBounds(linha.getBounds());\n</script></body></html>\n");
    fclose(csv);
    fclose(html);
    printf("\nMapa: build/rota_q8.html | CSV: build/rota_q8.csv\n");
}

int main(void) {
    // Preenche a matriz de distancias
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            dist[i][j] = haversine(cidades[i].lat, cidades[i].lon,
                                   cidades[j].lat, cidades[j].lon);
        }
    }

    printf("=== Questao 8: caixeiro viajante (19 municipios A/B do RN, saida em Acari) ===\n");
    printf("Grafo completo: %d vertices, %d arestas\n", N, N * (N - 1) / 2);

    int rotaGulosa[N], rotaOtima[N];
    double gulosa = vizinhoMaisProximo(rotaGulosa);
    double otima = heldKarp(rotaOtima);

    mostrarRota("Vizinho mais proximo (comparacao)", rotaGulosa, gulosa);
    mostrarRota("Rota OTIMA (Held-Karp)", rotaOtima, otima);
    printf("\nA rota otima e %.2f km mais curta que a gulosa.\n", gulosa - otima);

    gerarMapa(rotaOtima);
    return 0;
}