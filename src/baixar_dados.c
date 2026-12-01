// baixar_dados.c - baixa os municipios UMA vez e salva em dados/municipios.csv
// Formato de cada linha: codigo;nome;uf;latitude;longitude
//
// Uso:
//   ./build/baixar_dados RN PB CE     (so esses estados - questoes 2 a 6)
//   ./build/baixar_dados              (Brasil inteiro - questao 7)
//   ./build/baixar_dados -j 4 ...     (4 processos ao mesmo tempo, mais rapido)
//
// Se parar no meio, rode de novo: ele pula quem ja foi baixado.
#define _POSIX_C_SOURCE 200809L

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "ibge_api.h"

#define ARQUIVO "dados/municipios.csv"

// Os 2 primeiros digitos do codigo IBGE indicam o estado
const char *ufPorCodigo(int codigo) {
    switch (codigo / 100000) {
    case 11: return "RO"; case 12: return "AC"; case 13: return "AM";
    case 14: return "RR"; case 15: return "PA"; case 16: return "AP";
    case 17: return "TO"; case 21: return "MA"; case 22: return "PI";
    case 23: return "CE"; case 24: return "RN"; case 25: return "PB";
    case 26: return "PE"; case 27: return "AL"; case 28: return "SE";
    case 29: return "BA"; case 31: return "MG"; case 32: return "ES";
    case 33: return "RJ"; case 35: return "SP"; case 41: return "PR";
    case 42: return "SC"; case 43: return "RS"; case 50: return "MS";
    case 51: return "MT"; case 52: return "GO"; case 53: return "DF";
    default: return "??";
    }
}

// Contexto da callback: vetor dinamico de codigos + filtro de UFs
typedef struct {
    int *codigos;
    int quantidade;
    int capacidade;
    const char *ufs;
} Contexto;

// Chamada pela biblioteca para cada municipio do Brasil
int guardarCodigo(int codigo, const char *nome, void *contexto) {
    Contexto *ctx = contexto;
    (void)nome;
    if (ctx->ufs != NULL && strstr(ctx->ufs, ufPorCodigo(codigo)) == NULL) {
        return 1; // fora do filtro: ignora e continua
    }
    if (ctx->quantidade == ctx->capacidade) {
        ctx->capacidade = ctx->capacidade == 0 ? 1024 : ctx->capacidade * 2;
        ctx->codigos = realloc(ctx->codigos, ctx->capacidade * sizeof(int));
    }
    ctx->codigos[ctx->quantidade++] = codigo;
    return 1; // diferente de zero = continua
}

// Verifica se o codigo ja esta no arquivo (para retomar)
int jaBaixado(const int *feitos, int n, int codigo) {
    for (int i = 0; i < n; i++) {
        if (feitos[i] == codigo) return 1;
    }
    return 0;
}

// Consulta um municipio (ate 3 tentativas) e grava uma linha no arquivo
int baixarUm(int codigo, int arquivo) {
    Municipio m;
    IbgeStatus status = IBGE_ERRO_CONEXAO;
    for (int t = 0; t < 3 && status != IBGE_OK; t++) {
        status = ibgeBuscarMunicipio(codigo, &m);
        if (status != IBGE_OK) sleep(1);
    }
    if (status != IBGE_OK) {
        fprintf(stderr, "  falhou %d: %s\n", codigo, ibgeStatusMensagem(status));
        return 0;
    }
    char linha[512];
    int n = snprintf(linha, sizeof linha, "%d;%s;%s;%.6f;%.6f\n",
                     m.codigo, m.nome, m.uf, m.latitude, m.longitude);
    // Um unico write: processos paralelos nao misturam as linhas
    return write(arquivo, linha, n) == n;
}

int main(int argc, char *argv[]) {
    int processos = 1;
    char ufs[256] = "";

    // Le os argumentos: -j N e a lista de UFs
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-j") == 0 && i + 1 < argc) {
            processos = atoi(argv[++i]);
            if (processos < 1) processos = 1;
        } else {
            strncat(ufs, argv[i], sizeof ufs - strlen(ufs) - 2);
            strcat(ufs, " ");
        }
    }

    // 1) Lista os codigos de todos os municipios (filtrando as UFs)
    Contexto ctx = {NULL, 0, 0, ufs[0] ? ufs : NULL};
    printf("Listando municipios...\n");
    IbgeStatus status = ibgeListarMunicipios(guardarCodigo, &ctx);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro: %s\n", ibgeStatusMensagem(status));
        return 1;
    }

    // 2) Le os codigos que ja estao no arquivo
    mkdir("dados", 0755);
    int *feitos = malloc((ctx.quantidade + 6000) * sizeof(int));
    int numFeitos = 0;
    FILE *f = fopen(ARQUIVO, "r");
    if (f != NULL) {
        char linha[512];
        int cod;
        while (fgets(linha, sizeof linha, f) && numFeitos < ctx.quantidade + 6000) {
            if (sscanf(linha, "%d;", &cod) == 1) feitos[numFeitos++] = cod;
        }
        fclose(f);
    }

    // Separa os que ainda faltam baixar
    int *pendentes = malloc((ctx.quantidade + 1) * sizeof(int));
    int numPendentes = 0;
    for (int i = 0; i < ctx.quantidade; i++) {
        if (!jaBaixado(feitos, numFeitos, ctx.codigos[i])) {
            pendentes[numPendentes++] = ctx.codigos[i];
        }
    }
    printf("%d municipios | ja baixados: %d | faltam: %d\n",
           ctx.quantidade, ctx.quantidade - numPendentes, numPendentes);
    fflush(stdout);

    // 3) Baixa os que faltam. Com -j N, cada processo pega 1 a cada N
    int arquivo = open(ARQUIVO, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (arquivo < 0) {
        perror(ARQUIVO);
        return 1;
    }
    for (int p = 0; p < processos; p++) {
        pid_t pid = processos > 1 ? fork() : 0;
        if (pid == 0) {
            int ok = 0;
            for (int i = p; i < numPendentes; i += processos) {
                if (baixarUm(pendentes[i], arquivo) && ++ok % 25 == 0) {
                    printf("  [processo %d] %d baixados\n", p, ok);
                    fflush(stdout);
                }
            }
            if (processos > 1) _exit(0);
        }
    }
    if (processos > 1) {
        while (wait(NULL) > 0) {
        }
    }
    close(arquivo);

    printf("Pronto! Dados salvos em %s\n", ARQUIVO);
    printf("Se algum falhou, rode o mesmo comando de novo.\n");

    free(feitos);
    free(pendentes);
    free(ctx.codigos);
    return 0;
}