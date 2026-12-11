#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define QTD_vertices 500

//cria um digrafo

void construir(int matriz[QTD_vertices][QTD_vertices], int aleatorio)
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

            matriz[i][j] = adjacencia;
        }
    }
}

void ordenarTopogicoRecursivo(int digrafo[QTD_vertices][QTD_vertices], int visitado[QTD_vertices], int vertice)
{
    int i;

    visitado[vertice] = 1;

    for ( i = 0; i < QTD_vertices; i++)
    {
        if(digrafo[vertice][i])
        {
            if (! visitado[i])
            {
                ordenarTopogicoRecursivo(digrafo, visitado, i);
            }
            
        }
    }

    printf("%d\t", vertice);
    
}




void ordenaTopologico(int digrafo[QTD_vertices][QTD_vertices])
{
    int vertice;
    int visitado[QTD_vertices];

    for ( vertice = 0; vertice < QTD_vertices; vertice++)
    {
        visitado[vertice] = 0;
    }

    for (vertice = 0; vertice < QTD_vertices; vertice++)
    {
        if (! visitado[vertice])
        {
            ordenarTopogicoRecursivo(digrafo, visitado, vertice);
        }
    }

    printf("\n");
    
}

int main(){
    int matriz[QTD_vertices][QTD_vertices];

    srand(time(NULL));

    construir(matriz, 1);

    ordenaTopologico(matriz);
}