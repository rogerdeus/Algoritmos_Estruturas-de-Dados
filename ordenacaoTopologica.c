#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define QTD_vertices 500

void construir(int matirz[QTD_vertices][QTD_vertices], int aleatorio)
{
    int adjacencia =0;
    int i =0;
    int j =0;
    char *leitor = (char *)malloc(sizeof(char));

    for(i =0 ; i< (QTD_vertices); i++)
    {
        for (j =0 ; j < QTD_vertices; j++)
        {
            if (aleatorio)
            {
                adjacencia = ((rand() % 10) == 0);
            } else{
                printf("Digite <s> se %d for adjacente ao %d: ", i, j);
                char *leitor =(char *)malloc(1024 * sizeof(char));
                scanf("%s", leitor);
                adjacencia = (strcmp(leitor, "s") == 0);
            }

            matirz[i][j] = adjacencia;
            matirz[j][i] = adjacencia;
        }
    }
}
