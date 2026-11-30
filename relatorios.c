#include <stdio.h>
#include <string.h>
#include "veiculos.h"

// Ordena os veiculos pelo modelo em ordem alfabetica
void ordenarPorModelo(Veiculos veiculos[], int quantidade){
    int i, j;
    Veiculos auxiliar;

    for(i = 0; i < quantidade - 1; i++){
        for(j = 0; j < quantidade - i - 1; j++){

            if(strcmp(veiculos[j].modelo, veiculos[j + 1].modelo) > 0){

                auxiliar = veiculos[j];
                veiculos[j] = veiculos[j + 1];
                veiculos[j + 1] = auxiliar;

            }
        }
    }
}

// Le os veiculos cadastrados no arquivo
int carregarVeiculos(Veiculos veiculos[]){

    FILE *arquivo = fopen("veiculos.bin", "rb");

    if(arquivo == NULL){
        return 0;
    }

    int quantidade = 0;

    while(quantidade < 1000 &&
          fread(&veiculos[quantidade], sizeof(Veiculos), 1, arquivo) == 1){

        quantidade++;
    }

    fclose(arquivo);

    return quantidade;
}

// Relatorio de veiculos por marca
void relatorioPorMarca(){

    Veiculos veiculos[1000];
    char marca[30];
    int quantidade, i;
    int encontrou = 0;

    quantidade = carregarVeiculos(veiculos);

    if(quantidade == 0){
        printf("Nenhum veiculo cadastrado.\n");
        return;
    }

    printf("Digite a marca desejada: ");
    scanf(" %29[^\n]", marca);

    ordenarPorModelo(veiculos, quantidade);

    printf("\nVeiculos da marca %s:\n", marca);

    for(i = 0; i < quantidade; i++){

        if(strcmp(veiculos[i].marca, marca) == 0){

            printf("Placa: %s\n", veiculos[i].placa);
            printf("Modelo: %s\n", veiculos[i].modelo);
            printf("Ano: %d\n\n", veiculos[i].ano);

            encontrou = 1;
        }
    }

    if(encontrou == 0){
        printf("Nenhum veiculo dessa marca foi encontrado.\n");
    }
}

// Relatorio de veiculos por marca
void relatorioPorMarca(){

    Veiculos veiculos[1000];
    char marca[30];
    int quantidade, i;
    int encontrou = 0;

    quantidade = carregarVeiculos(veiculos);

    if(quantidade == 0){
        printf("Nenhum veiculo cadastrado.\n");
        return;
    }

    printf("Digite a marca desejada: ");
    scanf(" %29[^\n]", marca);

    ordenarPorModelo(veiculos, quantidade);

    printf("\nVeiculos da marca %s:\n", marca);

    for(i = 0; i < quantidade; i++){

        if(strcmp(veiculos[i].marca, marca) == 0){

            printf("Placa: %s\n", veiculos[i].placa);
            printf("Modelo: %s\n", veiculos[i].modelo);
            printf("Ano: %d\n\n", veiculos[i].ano);

            encontrou = 1;
        }
    }

    if(encontrou == 0){
        printf("Nenhum veiculo dessa marca foi encontrado.\n");
    }
}