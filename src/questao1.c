#include <stdio.h>
#include <math.h>
#include "ibge_api.h"

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846

double haversine(double lat1, double lon1, double lat2, double lon2) {
    // Passo 1: graus -> radianos
    double phi1 = lat1 * PI / 180.0;
    double phi2 = lat2 * PI / 180.0;
    double lambda1 = lon1 * PI / 180.0;
    double lambda2 = lon2 * PI / 180.0;

    // Passo 2: diferenças
    double dPhi = phi2 - phi1;
    double dLambda = lambda2 - lambda1;

    // Passo 3: a = sen²(dPhi/2) + cos(phi1)·cos(phi2)·sen²(dLambda/2)
    double a = sin(dPhi / 2) * sin(dPhi / 2) +
               cos(phi1) * cos(phi2) * sin(dLambda / 2) * sin(dLambda / 2);

    // Passo 4: c = 2·atan2(√a, √(1−a))
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return RAIO_TERRA * c;
}

int main(void) {
    Municipio pdf, mossoro;

    // Busca as duas cidades na API do IBGE
    IbgeStatus s1 = ibgeBuscarMunicipio(2409407, &pdf);
    IbgeStatus s2 = ibgeBuscarMunicipio(2408003, &mossoro);

    // Verifica se as consultas deram certo
    if (s1 != IBGE_OK || s2 != IBGE_OK) {
        fprintf(stderr, "Erro na consulta: %s\n",
                ibgeStatusMensagem(s1 != IBGE_OK ? s1 : s2));
        return 1;
    }

    // Mostra os dados das duas cidades
    printf("%s | codigo %d | lat %.6f | lon %.6f\n",
           pdf.nome, pdf.codigo, pdf.latitude, pdf.longitude);
    printf("%s | codigo %d | lat %.6f | lon %.6f\n",
           mossoro.nome, mossoro.codigo, mossoro.latitude, mossoro.longitude);

    // Calcula e mostra a distância
    double d = haversine(pdf.latitude, pdf.longitude,
                         mossoro.latitude, mossoro.longitude);
    printf("\nDistancia: %.2f km\n", d);
    printf("(linha reta sobre a esfera, nao e a distancia por rodovia)\n");

    return 0;
}