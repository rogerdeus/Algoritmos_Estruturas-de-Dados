#include<stdlib.h>
#include<stdio.h>
#include<time.h>
#include<string.h>


///////////////declracao de constante 

#define QTD_vertices 4

void contruir(int matrizAdjacencias[QTD_vertices][QTD_vertices], int aleatorio){
    int adjacencia = 0;
    int i = 0;
    int j = 0;
    char *leitor = (char *)malloc(1024 * sizeof(char));

    for(i =0 ; i < (QTD_vertices -1) ; i++){
        for (j = (i +1 ); j < QTD_vertices ; j++){
            if (aleatorio)
            {
                adjacencia = (rand() % 2);
            }else {
                printf("digite <S> se %d for adjacente ao %d: ", i, j);
                scanf("%s", leitor);
                adjacencia = (strcmp(leitor, "s") == 0);
            }
            matrizAdjacencias[i][j] = adjacencia;
            matrizAdjacencias[j][i] = adjacencia;
        }
    }
}