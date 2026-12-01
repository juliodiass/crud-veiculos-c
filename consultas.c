//=======================================ARQUIVO FEITO POR LUIS=========================================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "veiculos.h" //recebe o cabeçalho compartilhado

//lista todos os veículos cadastrados
void listarVeiculos() { 

    //guarda endereço do arquivo e abre o arquivo binário de veículos no modo SOMENTE leitura
    FILE *arquivo = fopen("veiculos.bin","rb");

    //verifica se o arquivo foi aberto corretamente
    if (arquivo == NULL){ 
        printf("Nenhum veículo cadastrado.\n");
        return;
    }

    // cria uma variável do tipo Veiculos para armazenar cada registro lido
    Veiculos veiculo; 
    // inicializa um contador de veículos listados
    int qtd = 0; 

    //endereço de veiculo,tamanho do registro,quantidade de leitura, de onde é retirado
    while (fread(&veiculo, sizeof(Veiculos), 1, arquivo) == 1) { 

        //imprime carros em ordem com modelo, marca, placa e ano
        printf("============================================\n"); 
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
long buscarPorPlaca(FILE *arquivo, const char *placa) {

    Veiculos veiculo;
    long posicao;//tipo long permite numeros maiores

    // Percorre os registros do arquivo
    while (1) {

        // Guarda a posição atual do registro do ponteiro
        posicao = ftell(arquivo);

        // Verifica se conseguiu ler um veículo
        // se for igual a 1 ainda tem veículo, se for diferente encerra
        if (fread(&veiculo, sizeof(Veiculos), 1, arquivo) != 1) { 
            break;
        }
        //se a placa for igual retorna a posicao
        if (strcmp(veiculo.placa,placa) == 0){ 
            return posicao;
        }
    }
    return -1;//não achou veículo nenhum
}

// busca por placa
void buscarVeiculo(void) {

    // Abre o arquivo para leitura
    FILE *arquivo = fopen("veiculos.bin", "rb");

    if (arquivo == NULL) {
        printf("Nenhum veiculo cadastrado.\n");
        return;
    }

    char placa[8];
    Veiculos veiculo;
    long posicao;

    // Solicita a placa ao usuário
    printf("Digite a placa do veiculo: ");
    scanf(" %7s", placa);

    // Realiza a busca
    posicao = buscarPorPlaca(arquivo, placa);

    if (posicao == -1) {
        printf("Veiculo nao encontrado.\n");
    } 
    else {

        // Posiciona o ponteiro no início do registro encontrado
        //arquivo,posicao,origem
        fseek(arquivo, posicao, SEEK_SET);

        // Lê os dados do veículo encontrado
        if (fread(&veiculo, sizeof(Veiculos), 1, arquivo) == 1) {

            // Exibe os dados do veículo
            printf("\n========== VEICULO ENCONTRADO ==========\n");
            printf("PLACA: %s\n", veiculo.placa);
            printf("MODELO: %s\n", veiculo.modelo);
            printf("MARCA: %s\n", veiculo.marca);
            printf("ANO: %d\n", veiculo.ano);
            printf("========================================\n");
    }
    else {
            printf("Erro ao ler os dados do veiculo.\n");
        }
    }

    fclose(arquivo);
}

// Alteração de dados de veiculos cadastrados
void alterarVeiculo(void) {

    // Abre o arquivo para somente leitura e escrita 
    FILE *arquivo = fopen("veiculos.bin", "r+b"); 

    // Verifica se o arquivo foi aberto corretamente
    if (arquivo == NULL) {
        printf("Nenhum veiculo cadastrado.\n");
        return;
    }

    char placa[8];// Cria uma variável para armazenar a placa informada pelo usuário
    Veiculos veiculo;// Cria uma variável para armazenar os dados do veículo
    long posicao; // Armazena a posição do veículo dentro do arquivo

    // Solicita a placa do veículo que deseja alterar
    printf("Digite a placa do veiculo: ");
    scanf(" %7s", placa);

    // Procura o veículo no arquivo e retorna sua posição
    posicao = buscarPorPlaca(arquivo, placa);

    // Verifica se o veículo foi encontrado
    if (posicao == -1) {
        printf("Veiculo nao encontrado.\n");
        fclose(arquivo);
        return;
    }

    // Volta o ponteiro para o início do registro encontrado
    fseek(arquivo, posicao, SEEK_SET);

    // Lê os dados atuais do veículo
    if (fread(&veiculo, sizeof(Veiculos), 1, arquivo) != 1) {
        printf("Erro ao ler os dados do veiculo.\n");
        fclose(arquivo);
        return;
    }

    // Solicita os novos dados do veículo
     printf("Digite a nova marca: "); 
    if (scanf(" %29[^\n]", veiculo.marca) != 1) { // Lê a nova marca, permitindo espaços, e verifica a leitura.
        printf("Erro ao ler a marca.\n"); 
        fclose(arquivo); 
        return; 
    }

    printf("Digite o novo modelo: "); 
    if (scanf(" %29[^\n]", veiculo.modelo) != 1) { // Lê o novo modelo, permitindo espaços, e verifica a leitura. 
        printf("Erro ao ler o modelo.\n"); 
        fclose(arquivo); 
        return; 
    }

    printf("Digite o novo ano: "); 
    if (scanf("%d", &veiculo.ano) != 1) { // Lê o ano e verifica se foi digitado um número inteiro.
        printf("Ano invalido.\n"); 
        fclose(arquivo); 
        return; 
    }

    // Volta novamente para o início do registro
    fseek(arquivo, posicao, SEEK_SET);

    // Sobrescreve os dados antigos com os novos
    if (fwrite(&veiculo, sizeof(Veiculos), 1, arquivo) == 1) {
        printf("Veiculo alterado com sucesso!\n");
    } 
    else {
        printf("Erro ao alterar veiculo.\n");
    }

    // Fecha o arquivo
    fclose(arquivo);
}