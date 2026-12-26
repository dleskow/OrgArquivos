# Trabalho de Estrutura de Dados III
Esta matéria refere-se à organização de arquivos em disco e a grafos (pois é, nada a ver...).

Dessa forma, este trabalho implementa dois tipos de registros (um de tamanho fixo e outro de tamanho variável), convertendo suas informações de um `.csv` para um `.bin` e os relaciona utilizando grafos.

Especificações mais detalhadas encontram-se nos PDFs de especificação em `docs/`.

## Execução
Para enviar no RunCodes, basta executar `make zip` e enviar o arquivo `orgArq.zip`.

Para execução local, basta executar `make all` e `make run` para execução interativa.

Recomenda-se utilizar casos de teste prontos e redirecionamento do `stdin` em sua execução. Para tal, rode na pasta `bin/`: ela contém já os arquivos `.csv` e `.bin` convenientes para os testes necessários, bem como os próprios casos de teste do RunCodes em seus respectivos `.zip`.

## Organização do Repositório

### Especificações e Entregas
As especificações dos trabalhos encontram-se na pasta `docs/`, juntamente ao vídeo explicativo de cada parte do trabalho e as notas recebidas na pastas `docs/notas/`.

### Códigos
Os códigos encontram-se em `src/`, organizados da seguinte maneira:
- `src/main.c`: lida com as funcionalidades;
- `src/conectaPops`: 1º trabalho (registros de tamanho fixo e remoção com pilha);
- `src/pops`: 2º trabalho (registros com campos de tamanho variável e remoção com WorstFit (infelizmente));
- `src/analisaPops`3º trabalho (merge dos arquivos e algoritmos de grafos).

### Ambiente de Execução
Todos os arquivos convenientes para testes e execução encontram-se na pasta `bin/` e subpastas de acordo. Lá encontram-se até mesmo os casos de teste do RunCodes utilizados para avaliação parcial.

## Avaliação do Trabalho
A avaliação do trabalho foi feita não apenas sobre o resultado de suas execuções no RunCodes, como também sobre a qualidade e funcionamento interno do código, bem como a eficácia do vídeo em explicá-lo.

As notas recebidas neste trabalho foram:
- Trabalho 1: `7.1`
- Trabalho 2: `10.0`
- Trabalho 3: `10.0`
