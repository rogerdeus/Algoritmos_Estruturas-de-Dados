
//////////////////////////////////////
////codigo que executa uma arvore B///
/////////////////////////////////////

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define quantidade_chave 5
#define quantidade_filhos quantidade_chave + 1


struct no  
{
    /////// vetor de ponteiros
    int chaves[quantidade_chave];
    struct no *filhos[quantidade_filhos];
    int folha;
    int qtdChaves;

};

struct retornoRecursao
{
    int chaveDoMeio;
    struct no *filhoDoMeio;
};

/////////////////////////////////////
//funcao que insere uma chave no no/
///////////////////////////////////

struct no *inserirChaveNafolha(struct no *raiz, int numero)
{
    //contador
    int i = 0;
    //bol para achar
    int encontrei = 0;
    //indice correto
    int lugarcerto = 0;

    for (i = 0 ; i < raiz -> qtdChaves ; i++){
        //não precisa percorrer o vetor inteiro
        if(raiz ->chaves[i] < numero){
            
        }
    }
}


int main(){}