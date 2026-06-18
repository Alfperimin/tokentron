# Tokentron

Trabalho desenvolvido para a disciplina de **Estruturas de Dados I**.

## Descrição

O Tokentron é um motor de busca simplificado desenvolvido em linguagem C utilizando estruturas de dados clássicas. O sistema realiza o processamento de documentos de texto, constrói um vocabulário global indexado por tabela hash e permite consultas por similaridade utilizando o cálculo de produto escalar.

Durante o processamento, os documentos passam por etapas de normalização, tokenização e indexação, possibilitando a recuperação de documentos relevantes a partir de consultas realizadas pelo usuário.

## Funcionalidades

- Inserção de documentos em uma fila de processamento;
- Tratamento textual:
  - Remoção de acentos;
  - Conversão para letras minúsculas;
  - Remoção de pontuação;
  - Remoção de espaços duplicados;
- Tokenização dos documentos;
- Construção de vocabulário global utilizando tabela hash;
- Armazenamento da frequência dos termos em listas encadeadas ordenadas;
- Histórico das transformações utilizando pilha;
- Consulta por similaridade através de produto escalar;
- Ordenação dos resultados utilizando Árvore Binária de Busca (ABB).

## Estruturas de Dados Utilizadas

- Fila (documentos pendentes de processamento)
- Pilha (histórico de transformações)
- Tabela Hash (vocabulário global)
- Lista Encadeada Ordenada (índice invertido simplificado)
- Árvore Binária de Busca (ordenação dos resultados de consulta)

## Como compilar

```bash
gcc tokentron.c -o tokentron
```

## Como executar

```bash
./tokentron
```

## Como usar

Ao executar o programa, será exibido um menu com as seguintes opções:

1. Inserir arquivo na fila
2. Processar arquivos na fila
3. Exibir histórico
4. Exibir vocabulário global
5. Realizar consulta
6. Exibir documentos processados
7. Sair

### Exemplo

1. Crie arquivos `.txt` contendo textos.
2. Insira os arquivos na fila.
3. Execute o processamento.
4. Realize consultas utilizando palavras ou frases.
5. O sistema exibirá os documentos mais relevantes e seus respectivos scores.

## Tecnologias

- Linguagem C
- Compilador GCC

## Autores

- Eduardo de Araújo Alexandre
- Felipe Olavo Hino Barbosa