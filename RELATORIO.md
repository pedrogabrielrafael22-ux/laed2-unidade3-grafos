# Relatório — Atividade 03: Grafos e localização de municípios

**Disciplina:** Laboratório de Algoritmos e Estruturas de Dados II — UFERSA

**Professor:** Kennedy Lopes

**Integrantes:** Pedro Gabriel Rafael de Freitas, Rubens Guilherme Lopes do Nascimento e Luan Kauê Rodrigues da Silva. 

**Repositório:** https://github.com/pedrogabrielrafael22-ux/laed2-unidade3-grafos

---

## Metodologia

**Obtenção dos dados.** Os municípios foram obtidos com a biblioteca IBGE, usando `ibgeListarMunicipios` para listar os códigos e `ibgeBuscarMunicipio` para obter as coordenadas. Como cada consulta acessa a internet e as questões 2 a 7 usam centenas ou milhares de municípios, os dados foram salvos uma única vez em `dados/municipios.csv` pelo programa `src/baixar_dados.c`. Assim, as questões rodam em segundos e podem ser modificadas e executadas novamente sem repetir milhares de consultas à API.

Dos 5571 municípios listados pela API, 5570 foram obtidos com sucesso. O município de código 5101837 (Boa Esperança do Norte/MT, criado recentemente) retornou "resposta da API em formato inesperado" em todas as tentativas, porque a malha municipal dele ainda não está disponível no IBGE. Por isso, ele não entrou no grafo da questão 7.

**Distância.** Todas as distâncias foram calculadas pela fórmula de Haversine, com raio da Terra de 6371 km. O resultado é a distância de grande círculo (linha reta sobre a superfície da esfera), não a distância por rodovias. A implementação foi validada com o exemplo do enunciado: Natal–Pau dos Ferros = 326,38 km.

**Grafos.** Cada município é um vértice, cada conexão é uma aresta e o peso da aresta é a distância de Haversine. Os grafos das questões 5, 6 e 7 são não direcionados e representados por **listas de adjacência**: cada aresta {u, v} é inserida na lista de u e na lista de v. O grafo da questão 8 é completo e representado por **matriz de adjacência**.

**Estrutura do projeto.**

| Pasta / arquivo | Conteúdo |
| --- | --- |
| `include/`, `lib/` | Biblioteca IBGE fornecida pelo professor |
| `src/baixar_dados.c` | Baixa os municípios com a biblioteca e salva em `dados/municipios.csv` |
| `src/questao1.c` … `src/questao8.c` | Uma solução por questão |
| `src/municipios`, `src/grafo`, `src/caixeiro` (`.h` / `.c`) | Bibliotecas com as funções do trabalho, para reutilizar em outros programas |
| `build/` | Executáveis |
| `resultados/` | Saída de cada questão |

---

## Questão 1 — Distância entre duas cidades

**Pedido:** distância em linha reta entre Pau dos Ferros e Mossoró.
**Solução:** consulta dos dois municípios com `ibgeBuscarMunicipio` e aplicação da fórmula de Haversine.

| Município | Código IBGE | Latitude | Longitude |
| --- | ---: | ---: | ---: |
| Pau dos Ferros | 2409407 | -6.102950 | -38.158300 |
| Mossoró | 2408003 | -5.185750 | -37.347100 |

**Resultado: 135,86 km.**

Esse valor é a distância de grande círculo entre os pontos centrais aproximados dos dois municípios. Não corresponde à distância percorrida por rodovias, que é maior.

---

## Questão 2 — Dez cidades mais próximas de Pau dos Ferros

**Pedido:** os 10 municípios de RN, PB e CE mais próximos de Pau dos Ferros.
**Solução:** cálculo da distância de Pau dos Ferros até os outros 573 municípios. Os pares (município, distância) foram guardados em um vetor de `struct` e ordenados em ordem crescente com `qsort`.

| Posição | Município | UF | Código IBGE | Distância |
| ---: | --- | :---: | ---: | ---: |
| 1 | Francisco Dantas | RN | 2403905 | 9,38 km |
| 2 | São Francisco do Oeste | RN | 2411908 | 12,58 km |
| 3 | Rafael Fernandes | RN | 2410504 | 13,21 km |
| 4 | Encanto | RN | 2403301 | 16,80 km |
| 5 | Portalegre | RN | 2410207 | 17,13 km |
| 6 | Serrinha dos Pintos | RN | 2413557 | 18,87 km |
| 7 | Ereré | CE | 2304277 | 19,31 km |
| 8 | Marcelino Vieira | RN | 2407302 | 19,84 km |
| 9 | Água Nova | RN | 2400406 | 20,94 km |
| 10 | Taboleiro Grande | RN | 2413805 | 22,96 km |

Nove dos dez municípios são do RN. Ereré (CE) aparece em 7º lugar, por Pau dos Ferros estar próxima da divisa com o Ceará.

---

## Questão 3 — Cidades em um raio geográfico

**Pedido:** municípios do RN a no máximo 100 km de Mossoró **e** a no máximo 100 km de Pau dos Ferros.
**Solução:** para cada um dos 167 municípios do RN, cálculo das duas distâncias. O município entra no resultado só quando as duas são ≤ 100 km (interseção dos dois círculos).

| Município | Distância até Mossoró | Distância até Pau dos Ferros |
| --- | ---: | ---: |
| Apodi | 75,67 km | 61,85 km |
| Campo Grande | 79,22 km | 96,03 km |
| Caraúbas | 70,67 km | 72,90 km |
| Felipe Guerra | 52,18 km | 83,70 km |
| Itaú | 94,38 km | 41,73 km |
| Janduís | 91,14 km | 76,38 km |
| Olho d'Água do Borges | 97,06 km | 51,31 km |
| Severiano Melo | 95,15 km | 41,94 km |

**Total: 8 municípios** (de 167 do RN).

---

## Questão 5 — Existe rota entre duas cidades?

**Pedido:** grafo não direcionado com os municípios do RN, com aresta quando a distância é ≤ 20 km. Verificar com BFS ou DFS se existe rota entre Pau dos Ferros e Natal.
**Solução:** grafo com lista de adjacência e **busca em largura (BFS)** a partir de Pau dos Ferros, usando uma fila, um vetor `visitado` e um vetor `pai` para reconstruir o caminho.

| Grafo | Valor |
| --- | ---: |
| Vértices | 167 |
| Arestas | 318 |
| Municípios alcançados pela BFS a partir de Pau dos Ferros | 40 |

**Resultado: NÃO existe rota.** Com conexões de até 20 km, a BFS a partir de Pau dos Ferros alcança apenas 40 dos 167 municípios, e Natal não está entre eles. O grafo é desconexo: a região de Pau dos Ferros forma um componente separado do componente de Natal, então conexões de até 20 km não são suficientes para ligar as duas cidades.

---

## Questão 6 — Menor rota por distância

**Pedido:** grafo não direcionado com os municípios de RN, CE e PB, com aresta quando a distância é ≤ 30 km, inclusive entre estados. Menor rota entre Pau dos Ferros e João Pessoa pelo algoritmo de Dijkstra.
**Solução:** grafo com lista de adjacência e **Dijkstra** a partir de Pau dos Ferros. O vetor `dist[v]` guarda a menor distância conhecida até v. A cada passo, fecha o vértice aberto de menor `dist` e relaxa suas arestas. O vetor `pai` reconstrói o caminho.

| Grafo | Valor |
| --- | ---: |
| Vértices | 574 |
| Arestas | 2368 |

| # | Município | UF | Trecho | Acumulado |
| ---: | --- | :---: | ---: | ---: |
| 1 | Pau dos Ferros | RN | — | 0,00 km |
| 2 | Antônio Martins | RN | 29,05 km | 29,05 km |
| 3 | Catolé do Rocha | PB | 26,66 km | 55,72 km |
| 4 | São Bento | PB | 28,82 km | 84,54 km |
| 5 | Serra Negra do Norte | RN | 19,25 km | 103,79 km |
| 6 | São João do Sabugi | RN | 23,29 km | 127,08 km |
| 7 | Várzea | PB | 17,51 km | 144,58 km |
| 8 | São José do Sabugi | PB | 26,13 km | 170,71 km |
| 9 | Equador | RN | 18,73 km | 189,44 km |
| 10 | São Vicente do Seridó | PB | 23,95 km | 213,39 km |
| 11 | Olivedos | PB | 22,60 km | 236,00 km |
| 12 | Pocinhos | PB | 19,96 km | 255,96 km |
| 13 | Montadas | PB | 17,46 km | 273,42 km |
| 14 | Matinhas | PB | 19,11 km | 292,53 km |
| 15 | Juarez Távora | PB | 22,08 km | 314,61 km |
| 16 | Gurinhém | PB | 14,16 km | 328,78 km |
| 17 | Riachão do Poço | PB | 16,47 km | 345,25 km |
| 18 | Cruz do Espírito Santo | PB | 20,12 km | 365,37 km |
| 19 | João Pessoa | PB | 25,69 km | 391,06 km |

**Resultado: a rota existe, com 391,06 km em 18 trechos.** A rota alterna entre RN e PB, o que só é possível porque as arestas entre estados diferentes foram incluídas.

**Limite mínimo:** o programa também calcula o menor limite de aresta que ainda liga as duas cidades, procurando o caminho cujo maior trecho seja o menor possível. O resultado foi **19,72 km**. Ou seja, qualquer limite a partir de 19,72 km já permite uma rota entre Pau dos Ferros e João Pessoa, e o limite de 30 km do enunciado é suficiente.

---

## Questão 7 — Município com mais vizinhos por estado

**Pedido:** grafo com todos os municípios do Brasil, com aresta quando a distância é ≤ 15 km, sem limitar ao mesmo estado. Para cada UF e o DF, o município de maior grau, com empates e a quantidade de vizinhos em outra UF.
**Solução:** grafo com lista de adjacência. O grau de cada vértice é o tamanho da sua lista. Para cada UF, uma passada encontra o maior grau e outra mostra todos os municípios com esse grau. Para cada um, conta os vizinhos cuja UF é diferente.

| Grafo | Valor |
| --- | ---: |
| Vértices | 5570 |
| Arestas | 2965 |

**Estados com pelo menos um município com vizinhos:**

| UF | Município | Código IBGE | Vizinhos | Em outra UF |
| :---: | --- | ---: | ---: | ---: |
| AL | Belém | 2700805 | 4 | 0 |
| AL | Campestre | 2701357 | 4 | 1 |
| AL | Colônia Leopoldina | 2702108 | 4 | 2 |
| AL | Jacaré dos Homens | 2703403 | 4 | 0 |
| AL | Jundiá | 2703908 | 4 | 0 |
| AL | Mar Vermelho | 2704906 | 4 | 0 |
| AL | Monteirópolis | 2705408 | 4 | 0 |
| AL | Novo Lino | 2705606 | 4 | 1 |
| AL | Olho d'Água das Flores | 2705705 | 4 | 0 |
| AL | Porto de Pedras | 2707404 | 4 | 0 |
| AL | São Brás | 2708204 | 4 | 2 |
| AL | Tanque d'Arca | 2709004 | 4 | 0 |
| AL | Taquarana | 2709103 | 4 | 0 |
| AM | Nhamundá | 1303007 | 1 | 1 |
| AP | Itaubal | 1600253 | 1 | 0 |
| AP | Macapá | 1600303 | 1 | 0 |
| BA | Cruz das Almas | 2909802 | 5 | 0 |
| BA | Governador Mangabeira | 2911600 | 5 | 0 |
| BA | Muniz Ferreira | 2922201 | 5 | 0 |
| CE | Acarape | 2300150 | 3 | 0 |
| CE | Itaitinga | 2306256 | 3 | 0 |
| CE | Maracanaú | 2307650 | 3 | 0 |
| CE | Uruburetama | 2313807 | 3 | 0 |
| ES | Apiacá | 3200508 | 3 | 1 |
| ES | Bom Jesus do Norte | 3201100 | 3 | 1 |
| ES | São José do Calçado | 3204807 | 3 | 1 |
| GO | Nova Veneza | 5215009 | 4 | 0 |
| MA | Bernardo do Mearim | 2101939 | 2 | 0 |
| MA | Esperantinópolis | 2104008 | 2 | 0 |
| MA | Igarapé Grande | 2105203 | 2 | 0 |
| MA | Lago do Junco | 2105807 | 2 | 0 |
| MA | Lago dos Rodrigues | 2105948 | 2 | 0 |
| MA | Luís Domingues | 2106201 | 2 | 0 |
| MA | Matinha | 2106508 | 2 | 0 |
| MA | Olinda Nova do Maranhão | 2107456 | 2 | 0 |
| MA | Paço do Lumiar | 2107506 | 2 | 0 |
| MA | Pedreiras | 2108207 | 2 | 0 |
| MA | São Bento | 2110500 | 2 | 0 |
| MA | São Vicente Ferrer | 2111706 | 2 | 0 |
| MA | Trizidela do Vale | 2112233 | 2 | 0 |
| MG | Guarará | 3128501 | 6 | 0 |
| MG | São José da Lapa | 3162955 | 6 | 0 |
| PA | Ananindeua | 1500800 | 3 | 0 |
| PB | Lagoa de Dentro | 2508208 | 8 | 0 |
| PB | Lagoa Seca | 2508307 | 8 | 0 |
| PB | Pirpirituba | 2511806 | 8 | 0 |
| PE | Igarassu | 2606804 | 6 | 0 |
| PI | Lagoinha do Piauí | 2205540 | 5 | 0 |
| PR | Doutor Camargo | 4107306 | 4 | 0 |
| PR | Flórida | 4108106 | 4 | 0 |
| PR | Indianópolis | 4110409 | 4 | 0 |
| PR | Japurá | 4112405 | 4 | 0 |
| PR | Ourizona | 4117404 | 4 | 0 |
| PR | São Manoel do Paraná | 4125555 | 4 | 0 |
| RJ | Mesquita | 3302858 | 5 | 0 |
| RN | Luís Gomes | 2407005 | 8 | 3 |
| RS | Bom Princípio | 4302352 | 9 | 0 |
| RS | Lindolfo Collor | 4311627 | 9 | 0 |
| RS | Presidente Lucena | 4315149 | 9 | 0 |
| RS | Tupandi | 4322251 | 9 | 0 |
| SC | Bom Jesus do Oeste | 4202578 | 8 | 0 |
| SC | Sul Brasil | 4217758 | 8 | 0 |
| SE | Divina Pastora | 2802007 | 7 | 0 |
| SP | Carapicuíba | 3510609 | 7 | 0 |
| SP | Itapevi | 3522505 | 7 | 0 |
| SP | Jandira | 3525003 | 7 | 0 |
| SP | Suzano | 3552502 | 7 | 0 |
| TO | Combinado | 1705557 | 2 | 1 |
| TO | Novo Alegre | 1715150 | 2 | 1 |

**Estados em que nenhum município tem vizinho a até 15 km** (todos empatados com grau 0):

| UF | Municípios empatados com grau 0 |
| :---: | ---: |
| AC | 22 |
| DF | 1 (Brasília) |
| MS | 79 |
| MT | 141 |
| RO | 52 |
| RR | 15 |

A lista completa desses municípios, com código IBGE, está em `resultados/q7.txt`.

**Análise:**

- O maior grau do país é **9**, no **RS** (Bom Princípio, Lindolfo Collor, Presidente Lucena e Tupandi), região de municípios pequenos e muito próximos.
- No **RN**, o vencedor é **Luís Gomes**, com 8 vizinhos, 3 deles em outro estado. Luís Gomes fica na divisa com a Paraíba e o Ceará, o que mostra a importância de não limitar as arestas ao mesmo estado.
- Nos estados do Centro-Oeste e do Norte (MT, MS, RO, RR, AC), os municípios são muito extensos. Como as coordenadas representam o centro de cada município, nenhum par fica a menos de 15 km, e todos os municípios desses estados têm grau 0. O DF tem um único município (Brasília).
- O grafo tem apenas 2965 arestas para 5570 vértices: com o limite de 15 km, a maioria dos municípios brasileiros é isolada ou tem poucos vizinhos.

---

## Questão 8 — Caixeiro viajante

**Pedido:** grafo completo com os 19 municípios do RN iniciados por A ou B. Partindo de Acari, rota de menor distância que visite todos exatamente uma vez e volte a Acari.
**Solução:** grafo completo (19 vértices, 171 arestas) em matriz de adjacência. Testar todas as rotas seria inviável (18! ≈ 6,4 × 10¹⁵ possibilidades), então foi usado o algoritmo de **Held-Karp** (programação dinâmica), que é exato. O estado `custo[S][j]` guarda o menor caminho que sai de Acari, passa exatamente pelo conjunto S e termina em j. O conjunto S é representado por uma máscara de bits, totalizando 2¹⁸ × 18 ≈ 4,7 milhões de estados. Para comparação, também foi calculada a heurística gulosa do vizinho mais próximo.

**Rota ótima:**

| # | De | Para | Trecho | Acumulado |
| ---: | --- | --- | ---: | ---: |
| 1 | Acari | Bodó | 56,67 km | 56,67 km |
| 2 | Bodó | Barcelona | 56,22 km | 112,89 km |
| 3 | Barcelona | Brejinho | 65,52 km | 178,42 km |
| 4 | Brejinho | Baía Formosa | 43,86 km | 222,28 km |
| 5 | Baía Formosa | Arez | 30,33 km | 252,61 km |
| 6 | Arez | Bom Jesus | 47,92 km | 300,53 km |
| 7 | Bom Jesus | Bento Fernandes | 42,94 km | 343,47 km |
| 8 | Bento Fernandes | Angicos | 80,82 km | 424,29 km |
| 9 | Angicos | Afonso Bezerra | 22,97 km | 447,26 km |
| 10 | Afonso Bezerra | Alto do Rodrigues | 16,26 km | 463,53 km |
| 11 | Alto do Rodrigues | Assú | 44,81 km | 508,33 km |
| 12 | Assú | Areia Branca | 63,45 km | 571,78 km |
| 13 | Areia Branca | Baraúna | 69,37 km | 641,15 km |
| 14 | Baraúna | Apodi | 66,29 km | 707,44 km |
| 15 | Apodi | Água Nova | 81,40 km | 788,84 km |
| 16 | Água Nova | Alexandria | 40,48 km | 829,32 km |
| 17 | Alexandria | Antônio Martins | 18,38 km | 847,70 km |
| 18 | Antônio Martins | Almino Afonso | 19,93 km | 867,63 km |
| 19 | Almino Afonso | Acari | 126,18 km | 993,81 km |

**Resultado: rota ótima de 993,81 km.**

| Método | Distância total |
| --- | ---: |
| Held-Karp (ótimo) | **993,81 km** |
| Vizinho mais próximo (guloso) | 1.142,58 km |
| Diferença | 148,77 km (13% menor) |

A heurística gulosa sempre escolhe a cidade mais próxima, mas acaba presa no oeste do estado e precisa de um salto longo de 264,50 km (Água Nova → Barcelona). A rota ótima evita isso: percorre primeiro o litoral leste, depois o centro e o norte, e termina no oeste antes de voltar a Acari.

**Mapa:** o programa gera o mapa em `build/` e uma cópia foi salva em `resultados/`: `resultados/rota_q8.html` mostra a rota no mapa ao abrir no navegador, e `resultados/rota_q8.csv` pode ser importado no Google My Maps.

**Distância geográfica × Google Maps:** os 993,81 km são a soma de trechos em linha reta (Haversine). O Google Maps calcula a distância pelas rodovias, que contornam o relevo e seguem as estradas existentes, então a distância da mesma rota no Google Maps é sempre maior.

---

## Como compilar e executar

```bash
mkdir -p build resultados

# Baixar os dados (uma vez)
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/baixar_dados.c \
  -Llib -libge -Wl,-rpath,'$ORIGIN/../lib' -lm -o build/baixar_dados
./build/baixar_dados -j 4 RN PB CE   # questões 1 a 6
./build/baixar_dados -j 4            # Brasil inteiro (questão 7)

# Compilar
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/questao1.c \
  -Llib -libge -Wl,-rpath,'$ORIGIN/../lib' -lm -o build/questao1
for q in 2 3 5 6 7 8; do
  gcc -std=c11 -Wall -Wextra -Wpedantic src/questao$q.c -lm -o build/questao$q
done

# Executar
./build/questao1    # e assim por diante
```

### Bibliotecas do trabalho

As funções usadas nas questões também foram organizadas em bibliotecas em `src/`:

| Biblioteca | Conteúdo |
| --- | --- |
| `municipios.h` / `.c` | `Cidade`, `haversine`, `distancia`, `carregar`, `buscar` |
| `grafo.h` / `.c` | `montarGrafo`, `bfs`, `dfs`, `dijkstra`, `limiteMinimo`, `grau`, `imprimirCaminho` |
| `caixeiro.h` / `.c` | `caixeiroOtimo` (Held-Karp), `caixeiroGuloso`, `imprimirRota` |

Para compilar um programa que use as bibliotecas (ex.: `main.c` na raiz):

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Isrc main.c \
    src/municipios.c src/grafo.c src/caixeiro.c \
    -Llib -libge -Wl,-rpath,'$ORIGIN/../lib' -lm -o build/main
./build/main
```
