#include <stdio.h>

int jogo[3][3];
void imprime_matriz(void);
int checar_vez(int *contador, int *jogador1, int *jogador2);
void jogada(int *valor);
int checar_vitoria(int *contador, int *jogador1, int *jogador2);

int main() {
    int jogador1 = 0, jogador2 = 1; //convenção
    int i, j;
    int contador = 1;
    int valor;

    //init
    imprime_matriz();

    while (checar_vitoria(&contador, &jogador1, &jogador2)) {

        valor = checar_vez(&contador, &jogador1, &jogador2);
        contador ++;
        
        jogada(&valor);
        
        for (i=0; i<3; i++){
            for (j=0; j<3; j++) {
                printf("%d ", jogo[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}

void imprime_matriz(void){
    int i, j;

    for (i=0; i<3; i++){
        for (j=0; j<3; j++) {
            jogo[i][j] = -1;
        }
        
    }
}

int checar_vez(int *contador, int *jogador1, int *jogador2){
    int valor;

    if (*contador % 2 > 0) {
        printf("Vez do jogador 1\n");
        valor = *jogador1;
        }
    else {
        printf("Vez do jogador 2\n");
        valor = *jogador2;
    }
    
    return valor;
}

void jogada(int *valor){
    int linha, coluna;
    int erro=0;

    do {
        erro = 0;
        scanf ("%d %d", &linha, &coluna);
        printf("------------\n");
        if (!((linha >= 0) && (linha <=2)
                && (coluna >=0) && (coluna <=2))) {
            printf("Os valores de linha e coluna devem ser entre [0 2]\n");
            erro = 1;
        }
        else if (jogo[linha][coluna] >=0) {
            printf("A posicao deve estar desocupada\n");
            erro= 1;
            }
    }while (erro);
    
    jogo[linha][coluna] = *valor;
}

int checar_vitoria(int *contador, int *jogador1, int *jogador2){
    int i;

    for (i=0; i<3; i++){
        if (*contador>=5){
            if (((jogo[i+1][i+1] == jogo[i][i]) && (jogo[i+2][i+2] == jogo[i][i])) || //diagonal princ
                ((jogo[0][2]==jogo[1][1]) && (jogo[0][2]==jogo[2][0])) || //diagonal secund
                ((jogo[i][0]==jogo[i][1]) && (jogo[i][0]==jogo[i][2])) || //linha
                ((jogo[0][i]==jogo[1][i]) && (jogo[0][i]==jogo[2][i]))) { //coluna 
                if ((jogo[i][i]== *jogador1) || (jogo[i][0]== *jogador1) || (jogo[0][i]== *jogador1) || (jogo[0][2]== *jogador1)){
                    printf("Vitoria do Jogador1");
                    return 0;
                }
                else if ((jogo[i][i]== *jogador2) || (jogo[i][0]== *jogador2) || (jogo[0][i]== *jogador2) || (jogo[0][2]== *jogador2)){
                    printf("Vitoria do Jogador2");
                    return 0;
                }
                else{
                    return 1;
                }
            }
            else if (*contador == 9){
                printf("Empate");
                return 0;
            }
            else{
                return 1;
            }
        }
    }
    return 1;
}