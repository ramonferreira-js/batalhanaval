/* 
JOGO DE BATALHA NAVAL 
Desafio: Nível mestre
Nome: Ramon Ferreira
Curso: Engenharia de software
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BOARD_SIZE   10      // Tamanho do tabuleiro (10x10)
#define SHIP_SIZE    3       // Tamanho fixo dos navios
#define ABILITY_SIZE 5       // Tamanho das matrizes de habilidade (5x5)

// Valores para o tabuleiro
#define WATER 0             // Água
#define SHIP  3             // Navio
#define AOE   5             // Área de efeito da habilidade

//Inicializa todas as posições do tabuleiro com água (0).
void inicializarTabuleiro(int tabuleiro[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            tabuleiro[i][j] = WATER;
        }
    }
}

//Exibe a matriz do tabuleiro no console: 0 = água, 3 = navio, 5 = área de habilidade.
void imprimirTabuleiro(int tabuleiro[BOARD_SIZE][BOARD_SIZE]) {
    printf("   ");
    for (int j = 0; j < BOARD_SIZE; j++) {
        printf("%2d ", j);   // índices de coluna
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);   // índice de linha
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

//Posiciona um navio de tamanho SHIP_SIZE no tabuleiro.
int posicionarNavio(int tabuleiro[BOARD_SIZE][BOARD_SIZE],
                    int startRow, int startCol,
                    int dRow, int dCol) {
    int i;
    int row, col;

    // Validação de limites e sobreposição
    for (i = 0; i < SHIP_SIZE; i++) {
        row = startRow + i * dRow;
        col = startCol + i * dCol;

        if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
            return 0; // fora dos limites
        }

        if (tabuleiro[row][col] != WATER) {
            return 0; // sobreposição com outro navio
        }
    }

    // Posiciona efetivamente o navio
    for (i = 0; i < SHIP_SIZE; i++) {
        row = startRow + i * dRow;
        col = startCol + i * dCol;
        tabuleiro[row][col] = SHIP;
    }

    return 1;
}

//Constrói dinamicamente uma matriz 5x5 representando um cone apontado para baixo.
void construirHabilidadeCone(int habilidade[ABILITY_SIZE][ABILITY_SIZE]) {
    int centro = ABILITY_SIZE / 2;

    for (int i = 0; i < ABILITY_SIZE; i++) {
        for (int j = 0; j < ABILITY_SIZE; j++) {
            // Por padrão, tudo é 0 (não afetado)
            habilidade[i][j] = 0;

            // Cone usando a parte superior da matriz
            if (i <= centro && (abs(j - centro) <= i)) {
                habilidade[i][j] = 1;
            }
        }
    }
}

//Constrói dinamicamente uma matriz 5x5 em forma de cruz, com origem no centro da matriz.
void construirHabilidadeCruz(int habilidade[ABILITY_SIZE][ABILITY_SIZE]) {
    int centro = ABILITY_SIZE / 2;

    for (int i = 0; i < ABILITY_SIZE; i++) {
        for (int j = 0; j < ABILITY_SIZE; j++) {
            // 1 na linha central ou na coluna central
            if (i == centro || j == centro) {
                habilidade[i][j] = 1;
            } else {
                habilidade[i][j] = 0;
            }
        }
    }
}

//Constrói dinamicamente uma matriz 5x5 em forma de losango (vista frontal de um octaedro), com origem no centro.
void construirHabilidadeOctaedro(int habilidade[ABILITY_SIZE][ABILITY_SIZE]) {
    int centro = ABILITY_SIZE / 2;

    for (int i = 0; i < ABILITY_SIZE; i++) {
        for (int j = 0; j < ABILITY_SIZE; j++) {
            int distanciaManhattan = abs(i - centro) + abs(j - centro);
            if (distanciaManhattan <= centro) {
                habilidade[i][j] = 1;
            } else {
                habilidade[i][j] = 0;
            }
        }
    }
}

// Sobrepõe a matriz de habilidade ao tabuleiro, utilizando um ponto de origem (linhaOrigem, colunaOrigem) no tabuleiro, que corresponde ao centro da matriz de habilidade.
void aplicarHabilidadeNoTabuleiro(int tabuleiro[BOARD_SIZE][BOARD_SIZE],
                                  int habilidade[ABILITY_SIZE][ABILITY_SIZE],
                                  int linhaOrigem, int colunaOrigem) {
    int centro = ABILITY_SIZE / 2;

    for (int i = 0; i < ABILITY_SIZE; i++) {
        for (int j = 0; j < ABILITY_SIZE; j++) {

            if (habilidade[i][j] == 1) {
                int linhaTab = linhaOrigem + (i - centro);
                int colunaTab = colunaOrigem + (j - centro);

                // Verifica limites do tabuleiro
                if (linhaTab < 0 || linhaTab >= BOARD_SIZE ||
                    colunaTab < 0 || colunaTab >= BOARD_SIZE) {
                    continue; // ignora posições fora do tabuleiro
                }

                // Marca área afetada pela habilidade: se for água, vira AOE (5); se já for navio, mantém 3.
                if (tabuleiro[linhaTab][colunaTab] == WATER) {
                    tabuleiro[linhaTab][colunaTab] = AOE;
                }
            }
        }
    }
}

int main(void) {
    int tabuleiro[BOARD_SIZE][BOARD_SIZE];

    // Matrizes de habilidade (5x5) para cone, cruz e octaedro
    int habilidadeCone[ABILITY_SIZE][ABILITY_SIZE];
    int habilidadeCruz[ABILITY_SIZE][ABILITY_SIZE];
    int habilidadeOctaedro[ABILITY_SIZE][ABILITY_SIZE];

    //Inicializar tabuleiro 
    inicializarTabuleiro(tabuleiro);

    //Posicionar navios 

    //Navio 1: horizontal, linha 1, colunas 1 a 3
    if (!posicionarNavio(tabuleiro, 1, 1, 0, 1)) {
        printf("Erro ao posicionar o navio 1.\n");
        return EXIT_FAILURE;
    }

    //Navio 2: vertical, coluna 6, linhas 4 a 6
    if (!posicionarNavio(tabuleiro, 4, 6, 1, 0)) {
        printf("Erro ao posicionar o navio 2.\n");
        return EXIT_FAILURE;
    }

    //Navio 3: diagonal principal (descendo para a direita), começando em (0, 7): (0,7), (1,8), (2,9)
    if (!posicionarNavio(tabuleiro, 0, 7, 1, 1)) {
        printf("Erro ao posicionar o navio 3.\n");
        return EXIT_FAILURE;
    }

    //Navio 4: diagonal secundária (descendo para a esquerda), começando em (7, 2): (7,2), (8,1), (9,0)
    if (!posicionarNavio(tabuleiro, 7, 2, 1, -1)) {
        printf("Erro ao posicionar o navio 4.\n");
        return EXIT_FAILURE;
    }

    // Construir matrizes de habilidades 
    construirHabilidadeCone(habilidadeCone);
    construirHabilidadeCruz(habilidadeCruz);
    construirHabilidadeOctaedro(habilidadeOctaedro);

    //Definir pontos de origem das habilidades no tabuleiro (coordenadas escolhidas de modo que a matriz 5x5 caiba inteira)
    int origemConeLinha      = 2;
    int origemConeColuna     = 4;

    int origemCruzLinha      = 7;
    int origemCruzColuna     = 7;

    int origemOctaedroLinha  = 5;
    int origemOctaedroColuna = 2;

    //Aplicar habilidades no tabuleiro
    aplicarHabilidadeNoTabuleiro(tabuleiro, habilidadeCone,
                                 origemConeLinha, origemConeColuna);

    aplicarHabilidadeNoTabuleiro(tabuleiro, habilidadeCruz,
                                 origemCruzLinha, origemCruzColuna);

    aplicarHabilidadeNoTabuleiro(tabuleiro, habilidadeOctaedro,
                                 origemOctaedroLinha, origemOctaedroColuna);

    //Exibir tabuleiro final com navios (3) e áreas de efeito (5)
    printf("TABULEIRO FINAL (0 = agua, 3 = navio, 5 = area de habilidade)\n\n");
    imprimirTabuleiro(tabuleiro);

    return EXIT_SUCCESS;
}
