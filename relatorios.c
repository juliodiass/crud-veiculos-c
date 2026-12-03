
//============================== ARQUIVO FEITO POR EMANUEL ==============================

#include <stdio.h>
#include <string.h>
#include "veiculos.h" // Recebe a estrutura Veiculos e os prototipos compartilhados


// Ordena os veiculos pelo modelo em ordem alfabetica
void ordenarPorModelo(Veiculos veiculos[], int quantidade){

    int i, j;
    Veiculos auxiliar;

    // Percorre os veiculos para comparar os modelos
    for(i = 0; i < quantidade - 1; i++){

        for(j = 0; j < quantidade - i - 1; j++){

            // Compara os modelos em ordem alfabetica
            if(strcmp(veiculos[j].modelo, veiculos[j + 1].modelo) > 0){

                // Troca os veiculos de posicao
                auxiliar = veiculos[j];
                veiculos[j] = veiculos[j + 1];
                veiculos[j + 1] = auxiliar;

            }
        }
    }
}


// Le os veiculos cadastrados no arquivo
int carregarVeiculos(Veiculos veiculos[]){

    // Abre o arquivo binario somente para leitura
    FILE *arquivo = fopen("veiculos.bin", "rb");

    // Verifica se o arquivo foi aberto corretamente
    if(arquivo == NULL){
        return 0;
    }

    int quantidade = 0;

    // Le os registros e armazena os veiculos no vetor
    while(quantidade < 1000 &&
          fread(&veiculos[quantidade], sizeof(Veiculos), 1, arquivo) == 1){

        quantidade++;
    }

    // Fecha o arquivo apos a leitura
    fclose(arquivo);

    return quantidade;
}


// Relatorio de veiculos por marca
void relatorioPorMarca(){

    Veiculos veiculos[1000];
    char marca[30];
    int quantidade, i;
    int encontrou = 0;

    // Carrega os veiculos cadastrados no arquivo
    quantidade = carregarVeiculos(veiculos);

    // Verifica se existem veiculos cadastrados
    if(quantidade == 0){
        printf("Nenhum veiculo cadastrado.\n");
        return;
    }

    // Solicita a marca desejada pelo usuario
    printf("Digite a marca desejada: ");
    scanf(" %29[^\n]", marca);

    // Organiza os veiculos pelo modelo
    ordenarPorModelo(veiculos, quantidade);

    printf("\nVeiculos da marca %s:\n", marca);

    // Percorre o vetor procurando a marca informada
    for(i = 0; i < quantidade; i++){

        // Compara a marca cadastrada com a marca informada
        if(strcmp(veiculos[i].marca, marca) == 0){

            // Exibe os dados dos veiculos encontrados
            printf("Placa: %s\n", veiculos[i].placa);
            printf("Modelo: %s\n", veiculos[i].modelo);
            printf("Ano: %d\n\n", veiculos[i].ano);

            encontrou = 1;
        }
    }

    // Informa caso nenhum veiculo seja encontrado
    if(encontrou == 0){
        printf("Nenhum veiculo dessa marca foi encontrado.\n");
    }
}


// Relatorio de veiculos por ano de fabricacao
void relatorioPorAno(){

    Veiculos veiculos[1000];
    int ano, quantidade, i;
    int encontrou = 0;

    // Carrega os veiculos cadastrados no arquivo
    quantidade = carregarVeiculos(veiculos);

    // Verifica se existem veiculos cadastrados
    if(quantidade == 0){
        printf("Nenhum veiculo cadastrado.\n");
        return;
    }

    // Solicita o ano de fabricacao desejado
    printf("Digite o ano de fabricacao: ");
    scanf("%d", &ano);

    // Organiza os veículos pelo modelo em ordem alfabética
    ordenarPorModelo(veiculos, quantidade);

    printf("\nVeiculos fabricados em %d:\n", ano);

    // Percorre o vetor procurando os veiculos do ano informado
    for(i = 0; i < quantidade; i++){

        if(veiculos[i].ano == ano){

            // Exibe os dados dos veiculos encontrados
            printf("Placa: %s\n", veiculos[i].placa);
            printf("Marca: %s\n", veiculos[i].marca);
            printf("Modelo: %s\n", veiculos[i].modelo);
            printf("Ano: %d\n\n", veiculos[i].ano);

            encontrou = 1;
        }
    }

    // Informa caso nenhum veiculo seja encontrado
    if(encontrou == 0){
        printf("Nenhum veiculo desse ano foi encontrado.\n");
    }
}
