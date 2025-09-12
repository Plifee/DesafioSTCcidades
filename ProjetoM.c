#include <stdio.h>

int main () {

float nota1, nota2, nota3;
float media; 

printf("*** MEDIA DE NOTAS ***** \n");

printf ("digite sua primeira nota \n");
scanf ("%f", &nota1);

printf ("digite sua primeira nota \n");
scanf ("%f", &nota2);

printf ("digite sua primeira nota \n");
scanf ("%f", &nota3);

media = (float) (nota1 + nota2 + nota3) /3; 

printf ("A media e: %.1f", media);


return 0;


}