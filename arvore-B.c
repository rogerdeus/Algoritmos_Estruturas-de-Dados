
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

void inserirChaveNafolha(struct no *raiz, int numero, struct no *filho)
{
    //contador
    int i = 0;
    //bol para achar
    int encontrei = 0;
    //indice correto
    int lugarcerto = 0;

    for (i = 0 ; i < raiz -> qtdChaves ; i++){
        //não precisa percorrer o vetor inteiro
        if(numero < raiz ->chaves[i]){
            encontrei = 1;
            lugarcerto = 1;
            break;

        }
    }
    if(! encontrei){
        lugarcerto = raiz -> qtdChaves;
    }

    for(i = raiz ->qtdChaves ; i >= lugarcerto ; i--){
        raiz -> chaves[i + 1] = raiz -> chaves[i];
        raiz -> filhos[i + 2] = raiz -> filhos[i + 1];
    }
    raiz -> chaves[lugarcerto] = numero;
    raiz -> filhos[lugarcerto] = filho;

    raiz -> qtdChaves++;

}

//funcao que imprime as chaves de um no

void imprimir_chavesDONO(struct no *raiz){
    int i = 0;
    for (int i = 0; i < raiz -> qtdChaves; i++)
    {
        printf("%d", raiz -> chaves[i]);
    }
    printf("\n");
}


//////////////////////
//funcao recursivo

struct retornoRecursao *inserirChaveNafolhaRecursivo(struct no *raiz, int chave, struct no *filho)
{
    int i = 0;

    if((! raiz -> folha) && (filho == NULL)){
        int indiceFilho = 0;
        int encontrei = 0;

        for (i = 0 ; i < raiz ->qtdChaves ; i++){
            if(raiz ->chaves[i] > chave){
                indiceFilho = i;
                encontrei = i;
                break;
            }

        }
        if(! encontrei){
            indiceFilho = raiz -> qtdChaves;
        }

        struct retornoRecursao *retorno = inserirChaveNafolhaRecursivo(
            raiz ->filhos[indiceFilho], chave, filho
        );

        if(retorno != NULL){
            retorno = inserirChaveNafolhaRecursivo(
                raiz, retorno ->chaveDoMeio, retorno ->filhoDoMeio
            );
        }
        return retorno;
    }



    if(raiz ->qtdChaves < quantidade_chave)
    {
        inserirChaveNafolha(raiz, chave, filho);
        return NULL;
    }

    int indiceDoMeio = (raiz ->qtdChaves / 2);
    int chaveDoMeio = raiz ->chaves[indiceDoMeio];

    struct no *novoNo = (struct no *) malloc(sizeof(struct no));
    novoNo ->folha = raiz ->folha;

    int novoIndice = 0;
    for(i = (indiceDoMeio + 1); i < raiz ->qtdChaves ; i++)
    {
        novoNo ->chaves[novoIndice] = raiz ->chaves[i];
        novoNo ->filhos[novoIndice] = raiz ->filhos[i];
        novoIndice++;
    }
    novoNo ->filhos[novoIndice] = raiz ->filhos[raiz ->qtdChaves];

    novoNo ->qtdChaves = indiceDoMeio - ((raiz ->qtdChaves % 2) == 0 ? 1 : 0);
    raiz ->qtdChaves = indiceDoMeio;

    if(chave < chaveDoMeio){
        inserirChaveNafolha(raiz,chave,filho);
    }else{
        inserirChaveNafolha(novoNo, chave, filho);
    }
    struct retornoRecursao *retorno = (struct retornoRecursao *)
    malloc(sizeof(struct retornoRecursao));
    retorno -> chaveDoMeio = chaveDoMeio;
    retorno ->filhoDoMeio = novoNo;

    return retorno;
}

struct no *inserirChaveNaArvore(struct no *raiz, int chave)
{
    struct retornoRecursao *retorno = inserirChaveNafolhaRecursivo(raiz,chave,NULL);

    if(retorno == NULL)
    {
        return raiz;
    }

    struct no *novaRaiz = (struct no *)malloc(sizeof(struct no));
    novaRaiz ->folha = 0;
    novaRaiz ->qtdChaves =1;
    novaRaiz ->chaves[0] = retorno ->chaveDoMeio;
    novaRaiz ->filhos[0] = raiz;
    novaRaiz ->filhos[1] = retorno -> filhoDoMeio;
    return novaRaiz;
}

void imprimir(struct no *raiz, char *indentacao){
    if (raiz == NULL)return;

    printf("%s", indentacao);
    imprimir_chavesDONO(raiz);

    char *temp = (char *) malloc(1024 * sizeof(char));
    strcpy(temp, indentacao);
    strcat(temp, "___");

    int i = 0;
    for(i = 0 ; i < raiz ->qtdChaves + 1 ; i++){
        imprimir(raiz ->filhos[i], temp);
    }
}


int main(){
    struct no *raiz = (struct no *) malloc(sizeof(struct no));
    raiz -> qtdChaves = 0;
    raiz ->folha = 1;

    time_t t;
    srand(time(&t));

    int i =0;
    int tamanho = 10;
    for(i = 0 ; i < tamanho; i++){
        raiz = inserirChaveNaArvore(raiz, rand() % tamanho);
    }

    imprimir(raiz, "");
}