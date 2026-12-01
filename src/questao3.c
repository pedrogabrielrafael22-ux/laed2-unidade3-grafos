// Questao 3 - Municipios do RN a ate 100 km de Mossoro E de Pau dos Ferros
#include <stdio.h>
#include <string.h>
#include <math.h>

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846
#define ARQUIVO "dados/municipios.csv"
#define MAX_MUNICIPIOS 6000
#define MOSSORO 2408003
#define PAU_DOS_FERROS 2409407
#define RAIO_KM 100.0

// Dados de uma cidade
typedef struct {
    int codigo;
    char nome[128];
    char uf[3];
    double lat, lon;
} Cidade;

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

int main(void) {
    static Cidade cidades[MAX_MUNICIPIOS];

    // Carrega so o RN
    int n = carregar(cidades, "RN");
    if (n == 0) return 1;

    // Procura as duas cidades de referencia
    int iMos = buscar(cidades, n, MOSSORO);
    int iPdf = buscar(cidades, n, PAU_DOS_FERROS);
    if (iMos == -1 || iPdf == -1) {
        printf("Mossoro ou Pau dos Ferros nao encontrada.\n");
        return 1;
    }

    printf("=== Questao 3: ate %.0f km de Mossoro E de Pau dos Ferros ===\n\n", RAIO_KM);
    printf("Municipio                    | ate Mossoro | ate Pau dos Ferros\n");

    // Testa cada cidade: as duas distancias precisam ser <= 100 km
    int encontrados = 0;
    for (int i = 0; i < n; i++) {
        double dMos = haversine(cidades[i].lat, cidades[i].lon,
                                cidades[iMos].lat, cidades[iMos].lon);
        double dPdf = haversine(cidades[i].lat, cidades[i].lon,
                                cidades[iPdf].lat, cidades[iPdf].lon);
        if (dMos <= RAIO_KM && dPdf <= RAIO_KM) {
            printf("%-28s | %8.2f km | %8.2f km\n", cidades[i].nome, dMos, dPdf);
            encontrados++;
        }
    }

    // Total encontrado
    printf("\nTotal: %d municipios (de %d do RN).\n", encontrados, n);
    return 0;
}