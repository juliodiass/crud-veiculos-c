# CRUD de Veículos em C

Sistema de gerenciamento de veículos desenvolvido em linguagem C, com armazenamento de registros em arquivo binário.

O projeto permite cadastrar, consultar, listar e alterar informações de veículos, utilizando conceitos de manipulação de arquivos, estruturas (`struct`), funções e modularização em C.

## Funcionalidades

- **Cadastro de veículos:** registro de novos veículos.
- **Listagem:** exibição de todos os veículos cadastrados.
- **Busca por placa:** localização de veículos utilizando a placa como identificador.
- **Alteração:** atualização das informações de veículos existentes.
- **Relatórios por marca:** organização dos veículos de acordo com a marca.
- **Relatórios por ano:** consulta dos veículos de acordo com o ano de fabricação.

## Tecnologias utilizadas

- Linguagem C
- Biblioteca padrão `stdio.h`
- Manipulação de arquivos binários (`fread`, `fwrite`, `fopen`, `fclose`)
- Estruturas de dados (`struct`)
- Git e GitHub para controle de versão e colaboração.

## Estrutura dos dados

Cada veículo é representado por uma estrutura contendo:

| Campo | Tipo |
|---|---|
| Placa | `char[8]` |
| Marca | `char[30]` |
| Modelo | `char[30]` |
| Ano | `int` |

Os registros são armazenados no arquivo binário `veiculos.bin`.

## Organização do projeto

O código é dividido em módulos, separando as responsabilidades de cadastro, consultas, alterações, menu e relatórios.

O arquivo `veiculos.h` centraliza a estrutura de dados e os protótipos das funções compartilhadas entre os módulos.

## Como executar

É necessário possuir um compilador C, como o GCC.

Com todos os arquivos `.c` na mesma pasta, sem outros programas com função `main`, é possível compilar utilizando:

```bash
gcc *.c -o crud-veiculos
```

Executar no Linux:

```bash
./crud-veiculos
```

No Windows:

```bash
crud-veiculos.exe
```

## Equipe de desenvolvimento

Projeto desenvolvido em colaboração por:

- **Emanuel:** cadastro e manipulação de arquivos.
- **Luis Fernando:** listagem, consultas e alterações de veículos.
- **Julio:** menu e relatórios.

## Objetivo

Aplicar conhecimentos da linguagem C no desenvolvimento colaborativo de um sistema funcional, utilizando modularização, manipulação de arquivos binários, estruturas de dados e controle de versão com Git e GitHub.

## Demonstração

As imagens abaixo foram capturadas durante testes interativos do programa.

### Menu principal
![Menu principal](assets/01-menu-principal.png)

### Listagem de veículos
![Listagem de veículos](assets/02-listagem-veiculos.png)

### Busca por placa
![Busca por placa](assets/03-busca-por-placa.png)

### Alteração de veículo
![Alteração de veículo](assets/04-alteracao-veiculo.png)

### Relatório por marca
![Relatório por marca](assets/05-relatorio-por-marca.png)

### Validação de placa duplicada
![Validação de placa duplicada](assets/06-bloqueio-placa-duplicada.png)
