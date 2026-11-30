//=======================================ARQUIVO FEITO POR LUIS=========================================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "veiculos.h" //recebe o cabeçalho compartilhado

//listagem de veículos
void listarVeiculos() { //lista todos os veículos cadastrados
    
    FILE *arquivo = fopen("veículos.bin","rb");//abre o arquivo binário de veículos no modo SOMENTE leitura 

    if (arquivo == NULL){ //verifica se o arquivo foi aberto corretamente
        printf("Nenhum veículo cadastrado.\n");
        return;
    }

    Veiculos veiculo; // cria uma variável do tipo Veiculos para armazenar cada registro lido
    int qtd = 0; // inicializa um contador de veículos listados
    
    while (fread(&veiculo, sizeof(Veiculos), 1, arquivo) == 1) { //enderço de veiculo,tamanho do registro,quantidade de leitura, de onde é retirado

        printf("============================================\n"); //imprime carros em ordem com modelo, marca, placa e ano
        printf("CARRO NÚMERO %d\n",qtd+1);
        printf("MODELO: %s\n",veiculo.modelo);
        printf("MARCA: %s\n",veiculo.marca);
        printf("PLACA: %s\n",veiculo.placa);
        printf("ANO: %d\n",veiculo.ano);
        printf("============================================\n");

        qtd++;//incrementa o contador
    }
    if (qtd == 0){
        printf("Nenhum veículo cadastrado\n");
    }
    fclose(arquivo);//fecha o arquivo
}

//busca veículo pela placa, como a placa já é parâmetro não é necessário pedir ela novamente dentro da função
Veiculos buscarPorPlaca(Veiculos *veiculos, int quantidade, char *placa) {
    // Desenvolver aqui
}

/* Busca pelo modelo */
void buscarVeiculo(Veiculos *veiculos, int quantidade) {
    // Desenvolver aqui
}

/* Alteracao de veiculos */
int alterarVeiculo(Veiculos *veiculos, int quantidade) {
    // Desenvolver aqui
    return 0;
}
