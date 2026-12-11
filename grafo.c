#include<stdlib.h>
#include<stdio.h>
#include<time.h>
#include<string.h>


///////////////declracao de constante 

#define QTD_vertices 1000

void construir(int matrizAdjacencias[QTD_vertices][QTD_vertices], int aleatorio){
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

void imprimir(int matrizAdjacencias[QTD_vertices][QTD_vertices])
{
    int i = 0;
    int j = 0;
    printf("vertice \t vizinhaca\n");
    for(i = 0 ; i < QTD_vertices; i++)
    {
        printf("%d \t\t ", i);
        for(j = 0; j <QTD_vertices; j++)
        {
            if (matrizAdjacencias[i][j])
            {
                printf("%d, ", j);
            }
            
        }
        printf("\n");
    }
}

void procurarMaiorGrau(int matrizAdjacencias[QTD_vertices][QTD_vertices])
{
    int i =0;
    int j =0;
    int contador =0;
    int maiorGrau =0;
    int vertice =0;

    for(i =0 ; i< QTD_vertices ; i++)
    { 
        contador = 0;
            for(j =0 ; j< QTD_vertices ; j++){

            
        if(matrizAdjacencias[i][j]){
            contador++;

        }
        if(contador > maiorGrau){
            vertice = i;
            maiorGrau = contador;
        }
    }
    }
    printf("o maior vertice mais popular e %d com grau %d\n", vertice, maiorGrau);
}

int main(){

    int grafo[QTD_vertices][QTD_vertices];
    int i =0;
    int j =0;

    time_t t;
    srand(time(&t));

    for(i = 0; i <QTD_vertices; i++)
    {
        for (j = 0; j < QTD_vertices; j++)
        {
            grafo[i][j] = 0;
        }
        
    }

    construir(grafo, 1);
    imprimir(grafo);
    procurarMaiorGrau(grafo);
}