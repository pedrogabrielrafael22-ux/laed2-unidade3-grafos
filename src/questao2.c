// Questao 2 - 10 municipios mais proximos de Pau dos Ferros (RN, PB e CE)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846
#define ARQUIVO "dados/municipios.csv"
#define MAX_MUNICIPIOS 6000
#define PAU_DOS_FERROS 2409407

// Dados de uma cidade
typedef struct {
    int codigo;
    char nome[128];
    char uf[3];
    double lat, lon;
} Cidade;

// Par cidade + distancia (para ordenar)
typedef struct {
    Cidade *cidade;
    double distancia;
} Par;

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

// Comparador do qsort: menor distancia primeiro
int compararPar(const void *a, const void *b) {
    double da = ((const Par *)a)->distancia;
    double db = ((const Par *)b)->distancia;
    if (da < db) return -1;
    if (da > db) return 1;
    return 0;
}

int main(void) {
    static Cidade cidades[MAX_MUNICIPIOS];
    static Par pares[MAX_MUNICIPIOS];

    // Carrega RN, PB e CE
    int n = carregar(cidades, "RN PB CE");
    if (n == 0) return 1;

    // Procura Pau dos Ferros
    int ref = -1;
    for (int i = 0; i < n; i++) {
        if (cidades[i].codigo == PAU_DOS_FERROS) ref = i;
    }
    if (ref == -1) {
        printf("Pau dos Ferros nao encontrada.\n");
        return 1;
    }

    // Calcula a distancia ate cada cidade (exceto ela mesma)
    int total = 0;
    for (int i = 0; i < n; i++) {
        if (i == ref) continue;
        pares[total].cidade = &cidades[i];
        pares[total].distancia = haversine(cidades[ref].lat, cidades[ref].lon,
                                           cidades[i].lat, cidades[i].lon);
        total++;
    }

    // Ordena por distancia
    qsort(pares, total, sizeof(Par), compararPar);

    // Mostra as 10 primeiras
    printf("=== Questao 2: 10 municipios mais proximos de Pau dos Ferros ===\n");
    printf("(%d municipios de RN, PB e CE analisados)\n\n", total);
    printf("Pos | Municipio                    | UF | Codigo  | Distancia\n");
    for (int i = 0; i < 10; i++) {
        printf("%3d | %-28s | %s | %d | %8.2f km\n", i + 1,
               pares[i].cidade->nome, pares[i].cidade->uf,
               pares[i].cidade->codigo, pares[i].distancia);
    }
    return 0;
}