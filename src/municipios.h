// municipios.h - dados das cidades: struct, Haversine, leitura do arquivo e busca
#ifndef MUNICIPIOS_H
#define MUNICIPIOS_H

#define RAIO_TERRA 6371.0
#define PI 3.14159265358979323846
#define ARQUIVO "dados/municipios.csv"
#define MAX_MUNICIPIOS 6000

// Dados de uma cidade
typedef struct {
    int codigo;
    char nome[128];
    char uf[3];
    double lat, lon;
} Cidade;

// Distancia em km entre dois pontos (Haversine)
double haversine(double lat1, double lon1, double lat2, double lon2);

// Distancia em km entre duas cidades (atalho para a haversine)
double distancia(Cidade *a, Cidade *b);

// Le dados/municipios.csv e guarda so as UFs pedidas (ex.: "RN PB CE").
// Retorna quantas cidades leu (0 se o arquivo nao abrir).
int carregar(Cidade *cidades, const char *ufs);

// Retorna o indice da cidade com esse codigo IBGE (ou -1 se nao achar)
int buscar(Cidade *cidades, int n, int codigo);

#endif
