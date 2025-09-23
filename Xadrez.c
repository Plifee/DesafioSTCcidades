#include <stdio.h>
// essa funçao , mover -- junto com uma variavel local "casas" dentro dela, ira verificar o ponto inicial 0
// e decrementa ela de acordo com o valor declarado no "main"
void moverTorre (int casas) {
    if (casas == 0) return;
    printf ("direita \n");
    moverTorre (casas -1);
}
void moverRainha (int casas) {
    if (casas == 0) return;
    printf (" Esquerda \n");
    moverRainha (casas -1);
}
void moverBispo (int casas) {
    if (casas == 0) return;
    printf ("Cima. direita \n");
    moverBispo (casas -1);
}
void moverBispoLoops(int casas) {
    for (int i = 0; i < casas; i++) {         
    for (int j = 0; j < 1; j++) {         
    printf("Cima, Direita\n");
    }
    }
}
// so de teste kk 
void pular() {
    printf ("\n");
}
// aqui, sao declarados uma variavel ja com um numero inicializado  , com 3 looping
// que começara do 0 e ira incrementar (++ ), ate chegar o valor ja definido , no caso cima 2x e direita apenas 1 a cada loop
// o looping sera executado na mesma quandidade de valores setadas de inicio
void moverCavalo (int movimentos) {
    int cima = 2;
    int direita = 1;

    for (int i =0 ; i < movimentos ; i++){
        for (int j =0; j< cima; j++){;
        printf ("cima \n"); 
        }
     for (int k= 0; k < direita; k++){
        printf ("direita \n");
     }
    if (i == movimentos -1){
    break; 
}
}
} 
// aqui ja declarando e setando os valores padroes de cada peça 
int main () {
    int casasTorre = 5;
    int casasBispo =5 ;
    int casasRainha =8 ;
    int movimentosCavalo =3 ;
// aqui, ele pega a funçao declarada a cima e compila com as variaveis setadas a cima e compara 
// no caso o da torre que o mais complexo , ele pega o valor setado 3 , que sera repetido  3x e faz o loopin
// e para cada valor setado cima e direita, ele ira se repetido pelo for, cima2x e direita 1
    printf ("Movimento da torre \n");
    moverTorre (casasTorre);
    pular; 

    printf ("Movimento do bispo \n"); 
    moverBispo(casasBispo);
    pular; 

    printf ("Mover bispo em loops \n");
    moverBispoLoops (casasBispo);
    pular; 

     printf("Movimento da Rainha:\n");
    moverRainha(casasRainha);
    pular;

    printf("Movimento do Cavalo:\n");
    moverCavalo(movimentosCavalo);
    pular;

    return 0;
}