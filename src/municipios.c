// municipios.c - implementacao das funcoes de municipios.h
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "municipios.h"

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

// Distancia em km entre duas cidades
double distancia(Cidade *a, Cidade *b) {
    return haversine(a->lat, a->lon, b->lat, b->lon);
}

// Le o arquivo e guarda so as UFs pedidas
int carregar(Cidade *cidades, const char *ufs) {
    FILE *f = fopen(ARQUIVO, "r");
    if (f == NULL) {
        printf("Erro: nao abriu %s (rode antes ./build/baixar_dados)\n", ARQUIVO);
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
