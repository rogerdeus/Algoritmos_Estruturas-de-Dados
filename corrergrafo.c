#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define QTD_vertices 1000

void construir(int matirz[QTD_vertices][QTD_vertices], int aleatorio)
{
    int adjacencia =0;
    int i =0;
    int j =0;
    char *leitor = (char *)malloc(sizeof(char));

    for(i =0 ; i< (QTD_vertices -1); i++)
    {
        for (j = (i +1) ; j < QTD_vertices; j++)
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

int procurarPercursoRecursivo
(int grafo[QTD_vertices][QTD_vertices], int visitado[QTD_vertices], int inicio, int fim)
{
    int vizinho = 0;
    if (inicio == fim){
        return 1;
    }

    visitado[inicio] =1;
    for(vizinho =0; vizinho <QTD_vertices ; vizinho++)
    {
        if ((grafo[inicio][vizinho]) && (! visitado[vizinho]))
        {
            if (procurarPercursoRecursivo(grafo, visitado, vizinho, fim))
            {
                printf("%d <- ", vizinho);
                return 1;
            }
        } 
    }
    return 0;
}


int procurarPercurso(int grafo[QTD_vertices][QTD_vertices], int inicio, int fim)
{
    int i = 0;
    int visitado[QTD_vertices];
    int encontrei = 0;

    for (i = 0; i < QTD_vertices; i++)
    {
        visitado[i] = 0;
    }

    if(procurarPercursoRecursivo(grafo, visitado, inicio, fim))
    {
        printf("%d\n", inicio);
    }else{
        printf("não exite caminho entre %d a %d", inicio, fim);
    }
}

int main(){
    int matriz[QTD_vertices][QTD_vertices];

    srand(time(NULL));

    construir(matriz, 1);

procurarPercurso(matriz, 0, 997);
}