#include <stdio.h>
#include <stdlib.h> /
#include <string.h>

#define TABULEIRO 10  // tamanho do tabuleiro (10x10)
#define HSIZE 7       // tamanho da matriz de habilidade (7x7)
#define AGUA 0        // vazio do tabuleiro
#define NAVIO 3
#define HABILIDADE 5  // valor que marca tamanho do ataque 

// Constroi o ataque em forma de "cone" 
  
void ataque_cone(int calc[HSIZE][HSIZE]) {
    int centro = HSIZE / 2;
    // inicializa
    for (int i = 0; i < HSIZE; i++)
        for (int j = 0; j < HSIZE; j++)
            calc[i][j] = 0;

    
    for (int i = 0; i < HSIZE; i++) {
        int largura = 1 + 2 * i;
        if (largura > HSIZE) largura = HSIZE;
        int meio = largura / 2;
        int inicio = centro - meio;
        int fim = centro + meio;
        for (int j = inicio; j <= fim; j++) {
            if (j >= 0 && j < HSIZE) calc[i][j] = 1;
        }
    }
}

// Cruz ataque 
void ataque_cruz(int calc[HSIZE][HSIZE]) {
    int centro = HSIZE / 2;
    for (int i = 0; i < HSIZE; i++)
        for (int j = 0; j < HSIZE; j++)
            calc[i][j] = (i == centro || j == centro) ? 1 : 0;
}

//"Octa atque
void ataque_octa(int calc[HSIZE][HSIZE]) {
    int centro = HSIZE / 2;
    int escala = HSIZE / 2;
    for (int i = 0; i < HSIZE; i++)
        for (int j = 0; j < HSIZE; j++) {
            int distancia = abs(i - centro) + abs(j - centro);
            calc[i][j] = (distancia <= escala) ? 1 : 0;
        }
}

// refaz a matriz de habilidade (HSIZExHSIZE) no tabuleiro TABULEIROxTABULEIRO 
// metade meu , metade gpt 
 
void overlay_habilidade(int tab[TABULEIRO][TABULEIRO],
                        int hab[HSIZE][HSIZE],
                        int originRow, int originCol) {
    int meio = HSIZE / 2;
    for (int i = 0; i < HSIZE; i++) {
        for (int j = 0; j < HSIZE; j++) {
            if (hab[i][j] == 1) {
                int targetRow = originRow - meio + i;
                int targetCol = originCol - meio + j;
                if (targetRow >= 0 && targetRow < TABULEIRO &&
                    targetCol >= 0 && targetCol < TABULEIRO) {
                    // marca com o valor da habilidade (poderia somar, sobrescrever, etc.)
                    tab[targetRow][targetCol] = HABILIDADE;
                }
            }
        }
    }
}
// Imprime o tabuleiro GPT 
void imprimir_tabuleiro(int tab[TABULEIRO][TABULEIRO]) {
    printf("Legenda: %d=Agua  %d=Navio  %d=Habilidade\n\n", AGUA, NAVIO, HABILIDADE);
    // cabeçalho de colunas
    printf("   ");
    for (int c = 0; c < TABULEIRO; c++) printf("%2d ", c);
    printf("\n");

    for (int i = 0; i < TABULEIRO; i++) {
        printf("%2d ", i);
        for (int j = 0; j < TABULEIRO; j++) {
            printf("%2d ", tab[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Imprime uma matriz HSIZExHSIZE (0/1) — ajuda para debug das habilidades  GPT
void imprimir_matriz_habilidade(int mat[HSIZE][HSIZE], const char *nome) {
    printf("Matriz %s (1 = afetado):\n", nome);
    for (int i = 0; i < HSIZE; i++) {
        for (int j = 0; j < HSIZE; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    int tab[TABULEIRO][TABULEIRO];

    // inicia tabuleiro 
    for (int i = 0; i < TABULEIRO; i++)
        for (int j = 0; j < TABULEIRO; j++)
            tab[i][j] = AGUA;

    // navios + ou - GPT
    tab[2][2] = NAVIO;
    tab[2][3] = NAVIO;
    tab[2][4] = NAVIO;
    tab[6][7] = NAVIO;
    tab[7][7] = NAVIO;
    tab[8][7] = NAVIO;
    tab[4][0] = NAVIO;

   
    int cone[HSIZE][HSIZE];
    int cruz[HSIZE][HSIZE];
    int octa[HSIZE][HSIZE];

    ataque_cone(cone);
    ataque_cruz(cruz);
    ataque_octa(octa);

    // GPT , inicia nas posiçoes dos ataques 
    int originConeRow = 1, originConeCol = 4;  // cone próximo ao topo
    int originCrossRow = 5, originCrossCol = 5; // cruz no centro
    int originOctaRow = 7, originOctaCol = 2;  // octa mais abaixo/à esquerda

    // sobrepõe habilidades (cuidando dos limites)
    overlay_habilidade(tab, cone, originConeRow, originConeCol);
    overlay_habilidade(tab, cruz, originCrossRow, originCrossCol);
    overlay_habilidade(tab, octa, originOctaRow, originOctaCol);

    // final tabuleiro
    imprimir_tabuleiro(tab);

    // exibe matrizes de habilidade para debug
    imprimir_matriz_habilidade(cone, "Cone");
    imprimir_matriz_habilidade(cruz, "Cruz");
    imprimir_matriz_habilidade(octa, "Octa");

    return 0;
}