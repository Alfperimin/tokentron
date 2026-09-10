#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Definição dos modelos básicos ------------------------------------------------- */

#define MAX_DADOS 100
#define MAX_DOCS 50
#define TAM_DADO 30
#define TAM_NOME 100
#define TAM_HASH 1000
#define MAX_VOCAB 1000
#define PASTA_ARQUIVOS "Entradas/"

/* Definição das estruturas de dados --------------------------------------------- */

typedef struct NoFila{
    char doc[TAM_NOME];
    struct NoFila *prox;
} NoFila;

typedef struct{
    NoFila *head;
    NoFila *tail;
} FilaDocs;


typedef struct NoPilha{
    char *registro;
    struct NoPilha *prox;
} NoPilha;

typedef struct{
    NoPilha* topo;
} Historico;


typedef struct {
    char palavras[MAX_DADOS][TAM_DADO];
    int quantidade;
} ListaTokens;


typedef struct{
    int id;
    char *lema;
} Dicionario;


typedef struct NoTab{
    char *dado;
    int id;
    struct NoTab *prox;
} NoTab;

typedef struct tabela{
    NoTab **tabela;
    int tam;
} Tabela;


typedef struct NoDoc{
    int id;
    int frequencia;
    struct NoDoc *prox;
} NoDoc;

typedef struct{
    struct NoDoc *head;
} ListaDocs;


typedef struct{
    char nome_documento[TAM_NOME];
    ListaDocs lista_docs;
} Processados;

typedef struct{
    Processados *documentos;
    int total_documents;
} RegProcessados;

typedef struct NoABB{
    int id_doc;
    float score;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

typedef struct{
    NoABB *raiz;
} ABB;


/* Definição de todas as funções do programa -------------------------------------- */

void inicializar_fila(FilaDocs *fila);
void inicializar_pilha(Historico *pilha);
void inicializar_dicionario(Dicionario *dicionario, int tam);
Tabela* criar_tabela(int tam);
NoDoc* criar_sentinela(ListaDocs *lista);
ListaDocs* inicializar_lista(ListaDocs *lista);
RegProcessados* inicializar_processados();

int hash(Tabela *th, const char *dado);
int verificar_tabela(Tabela *th, const char *dado);
void inserir_tabela(Tabela* th, const char *dado, int id);
void push(Historico *pilha,char *texto);
int fila_vazia(FilaDocs *fila);
void enqueue(FilaDocs *fila, char nome[]);
void dequeue(FilaDocs *fila);
void inserir_dicionario(Dicionario *dicionario, int id, char *lema);
char* buscar_dicionario(Dicionario *dicionario, int id);
void inserir_ordenado(ListaDocs *lista, int id, int frequencia);
void atualizar_lista(ListaDocs *lista, int id, int frequencia);
void exibir_lista(ListaDocs *lista, char *nome_documento, Dicionario *dicionario);
NoABB* attach(NoABB *raiz, int id_doc, float score);
void inserir_abb(ABB *arvore, int id_doc, float score);
void liberar_abb(NoABB *raiz);
void liberar_listaDoc(NoDoc *head);
void liberar_historico(Historico *pilha);
void liberar_hash(Tabela *th);
void liberar_dicionario(Dicionario *dicionario, int tam);
void liberar_base_dados(RegProcessados *bd);

char* copiar_string(const char *conteudo);
void remover_duplicados_adjacentes(ListaTokens *tokens, int index);
void exibir_historico(Historico *pilha);
char* ler_arquivo(const char *nome_arquivo);
void remover_acentos(char *entrada);
char converter_minusculas(char c);
char remover_pontuacao(char c);
void remover_espacos_duplicados(char *str);
void tokenizar(char *entrada, ListaTokens *tokens);
void exibir_resultados(NoABB *raiz, RegProcessados *bd);
void exibir_dicionario(Dicionario *dicionario, int max_vocab);
void exibir_base_dados(RegProcessados *bd, Dicionario *dicionario);

float produto_escalar(ListaDocs *consulta,ListaDocs *documentos);
void consultar(char *query, Tabela *th, RegProcessados *bd);
void processar(FilaDocs *fila, ListaTokens *tokens, Historico *pilha, Tabela *th, int *id, RegProcessados *bd, Dicionario *dicionario);

/* Definição das funções de inicialização das estruturas ------------------------- */

void inicializar_pilha(Historico *pilha){
    pilha->topo = NULL;
}

void inicializar_fila(FilaDocs *fila) {
    fila->head = NULL;
    fila->tail = NULL;
}

void inicializar_dicionario(Dicionario *dicionario, int tam){
    for(int i=0; i<tam; i++){
        dicionario[i].id = 0;
        dicionario[i].lema = NULL;
    }
}

Tabela* criar_tabela(int tam){
    Tabela* th = malloc(sizeof(Tabela));
    th->tabela = malloc(sizeof(NoTab*) * tam);
    th->tam = tam;

    for(int i=0;i<tam;i++){
        th->tabela[i] = NULL;
    }
    return th;
}

NoDoc* criar_sentinela(ListaDocs *lista){
    NoDoc *sentinela = malloc(sizeof(NoDoc));
    sentinela->id = -1; // ID de sentinela
    sentinela->frequencia = 0;
    sentinela->prox = NULL;
    lista->head = sentinela;

    return sentinela;
}

ListaDocs* inicializar_lista(ListaDocs *lista){
    criar_sentinela(lista);
    return lista;
}

RegProcessados* inicializar_processados(){
    RegProcessados *bd = malloc(sizeof(RegProcessados));
    bd->documentos = malloc(sizeof(Processados) * MAX_DOCS);
    bd->total_documents = 0;
    return bd;
}

/* Definição das funções de manipulação das estruturas --------------------------- */

int hash(Tabela *th, const char *dado){
    int soma = 0;
    int cmp = strlen(dado);

    for(int i=0;i<cmp;i++){
        soma = soma + dado[i];
    }

    return (soma % th->tam);
}

int verificar_tabela(Tabela *th, const char *dado){
    int indice = hash(th, dado);
    NoTab *atual = th->tabela[indice];

    while(atual!=NULL){
        if(strcmp(atual->dado, dado) == 0){
            return atual->id;
        }
        atual = atual->prox;
    }
    return 0;
}

void inserir_tabela(Tabela* th, const char *dado, int id){
    int indice = hash(th, dado);

    NoTab* novo = malloc(sizeof(NoTab));
    novo->dado = copiar_string(dado);
    novo->id = id;
    novo->prox = th->tabela[indice];
    th->tabela[indice] = novo;
}

void push(Historico *pilha,char *texto){
    NoPilha *novo = (NoPilha*)malloc(sizeof(NoPilha));
    if(!novo) return;

    novo->registro = copiar_string(texto);
    novo->prox = pilha->topo;
    pilha->topo = novo;
}

int fila_vazia(FilaDocs *fila) {
    return fila->head == NULL;
}

void enqueue(FilaDocs *fila, char nome[]) {
    NoFila *novo = (NoFila *)malloc(sizeof(NoFila));
    if (!novo) return;

    strcpy(novo->doc, nome);
    novo->prox = NULL;

    if (fila->head == NULL) {
        fila->head = novo;
        fila->tail = novo;
    } else {
        fila->tail->prox = novo;
        fila->tail = novo;
    }
}

void dequeue(FilaDocs *fila) {
    if (fila->head == NULL) return;

    NoFila *temp = fila->head;
    fila->head = fila->head->prox;

    if (fila->head == NULL) {
        fila->tail = NULL;
    }

    free(temp);
}

void inserir_dicionario(Dicionario *dicionario, int id, char *lema){
    dicionario[id].id = id;
    dicionario[id].lema = copiar_string(lema);
}

char* buscar_dicionario(Dicionario *dicionario, int id){
    if(dicionario[id].id == id){
        return dicionario[id].lema;
    }

    return NULL;
}

void inserir_ordenado(ListaDocs *lista, int id, int frequencia){
    NoDoc *novo = malloc(sizeof(NoDoc));
    novo->id = id;
    novo->frequencia = frequencia;
    novo->prox = NULL;

    // Caso 1: insere antes do primeiro nó (que pode ser o sentinela)
    // se a lista está vazia ou o primeiro nó já tem id maior
    if(lista->head->id == -1 || lista->head->id > id) {
        novo->prox = lista->head;
        lista->head = novo;
        return;
    }

    // Caso 2: percorre até encontrar o ponto certo
    // para antes do sentinela (id == -1) e ANTES de um nó com id maior
    NoDoc *atual = lista->head;
    while(atual->prox != NULL && atual->prox->id != -1 && atual->prox->id < id) {
        atual = atual->prox;
    }

    // Encadeia o novo nó no ponto encontrado
    novo->prox = atual->prox;
    atual->prox = novo;
}

void atualizar_lista(ListaDocs *lista, int id, int frequencia){
    if(lista->head == NULL){
        criar_sentinela(lista);
    }

    NoDoc *atual = lista->head;
    while(atual != NULL && atual->id != -1){
        if(atual->id == id){
            atual->frequencia += frequencia;
            return;
        }
        atual = atual->prox;
    }

    inserir_ordenado(lista, id, frequencia);
}

void exibir_lista(ListaDocs *lista, char *nome_documento, Dicionario *dicionario){
    NoDoc *atual = lista->head;

    printf("\nDocumento: %s\n", nome_documento);

    while(atual != NULL && atual->id != -1){

        printf(
            "[ID: %d | Palavra: %s | Freq: %d]\n",
            atual->id,
            buscar_dicionario(dicionario, atual->id),
            atual->frequencia
        );

        atual = atual->prox;
    }

    printf("[Sentinela]\n");
}

NoABB* attach(NoABB *raiz, int id_doc, float score){
    if(raiz == NULL){
        NoABB *novo = malloc(sizeof(NoABB));
        novo->id_doc = id_doc;
        novo->score = score;
        novo->esq = NULL;
        novo->dir = NULL;
        return novo;
    }

    if(score > raiz->score){
        raiz->dir = attach(raiz->dir, id_doc, score);
    } else {
        raiz->esq = attach(raiz->esq, id_doc, score);
    }

    return raiz;
}

void inserir_abb(ABB *arvore, int id_doc, float score){
    arvore->raiz = attach(arvore->raiz, id_doc, score);
}

void liberar_abb(NoABB *raiz) {
    if (raiz == NULL) return;
    liberar_abb(raiz->esq);
    liberar_abb(raiz->dir);
    free(raiz);
}

void liberar_listaDoc(NoDoc *head){
    //Função apenas para liberar a lista que vai ser usada para consulta
    NoDoc *atual = head;
    NoDoc *prox;

    while(atual!=NULL){
        prox = atual->prox;
        free(atual);
        atual = prox;
    }

}

void liberar_historico(Historico *pilha){
    NoPilha *atual = pilha->topo;

    while(atual != NULL){
        NoPilha *prox = atual->prox;
        free(atual->registro);
        free(atual);
        atual = prox;
    }

    pilha->topo = NULL;
}

void liberar_hash(Tabela *th){
    for(int i=0;i<th->tam;i++){
        NoTab *atual = th->tabela[i];

        while(atual != NULL){
            NoTab *prox = atual->prox;
            free(atual->dado);
            free(atual);
            atual = prox;
        }
    }

    free(th->tabela);
    free(th);
}

void liberar_dicionario(Dicionario *dicionario, int max_vocab){
    for(int i=0;i<max_vocab;i++){
        if(dicionario[i].lema != NULL){
            free(dicionario[i].lema);
            dicionario[i].lema = NULL;
        }
    }
}

void liberar_base_dados(RegProcessados *bd){
    for(int i=0;i<bd->total_documents;i++){
        NoDoc *atual = bd->documentos[i].lista_docs.head;

        while(atual != NULL){
            NoDoc *prox = atual->prox;
            free(atual);
            atual = prox;
        }
    }

    free(bd->documentos);
    free(bd);
}

/* Definição das funções de tratamento de dados ---------------------------------- */

char* copiar_string(const char *conteudo){
    char *copia = malloc(strlen(conteudo) + 1);
    if(copia!=NULL) return strcpy(copia, conteudo);
    else return NULL;
}

void remover_duplicados_adjacentes(ListaTokens *tokens, int index) {
    // Caso base: chegou ao fim
    if (index >= tokens->quantidade - 1) return;

    // Se o token atual é igual ao próximo (adjacente)
    if (strcmp(tokens->palavras[index], tokens->palavras[index + 1]) == 0) {
        // Remove o elemento em index+1 deslocando tudo para a esquerda
        for (int i = index + 1; i < tokens->quantidade - 1; i++) {
            strcpy(tokens->palavras[i], tokens->palavras[i + 1]);
        }
        tokens->quantidade--;
        // Não avança o index — verifica de novo na mesma posição
        // (pode haver triplicatas: "a a a")
        remover_duplicados_adjacentes(tokens, index);
    } else {
        // Só avança se não removeu
        remover_duplicados_adjacentes(tokens, index + 1);
    }
}

void exibir_historico(Historico *pilha){
    NoPilha *atual = pilha->topo;
    printf("\n----Historico da transformacoes----\n");
    while(atual!=NULL){
        printf("Estado: [%s]\n",atual->registro);
        printf("\n");
        atual = atual->prox;
    }
    printf("-------------------------------------\n");
}

char* ler_arquivo(const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "r");
    if(arq == NULL) return NULL;

    fseek(arq, 0, SEEK_END);
    long tam = ftell(arq);
    rewind(arq);

    char *conteudo = malloc(tam + 1);
    if (!conteudo) {
        fclose(arq);
        return NULL;
    }

    fread(conteudo, 1, tam, arq);
    conteudo[tam] = '\0';

    fclose(arq);
    return conteudo;
}

void remover_acentos(char *entrada) {
    unsigned char *s = (unsigned char *)entrada;
    unsigned char *d = s;

    while (*s) {
        if (s[0] == 0xC3) { // bloco latino UTF-8
            unsigned char b = s[1];
            char base = 0;

            if      (b == 0x81 || b == 0xA1) base = 'a'; // Á á
            else if (b == 0x80 || b == 0xA0) base = 'a'; // À à
            else if (b == 0x82 || b == 0xA2) base = 'a'; // Â â
            else if (b == 0x83 || b == 0xA3) base = 'a'; // Ã ã
            else if (b == 0x89 || b == 0xA9) base = 'e'; // É é
            else if (b == 0x88 || b == 0xA8) base = 'e'; // È è
            else if (b == 0x8A || b == 0xAA) base = 'e'; // Ê ê
            else if (b == 0x8D || b == 0xAD) base = 'i'; // Í í
            else if (b == 0x8C || b == 0xAC) base = 'i'; // Ì ì
            else if (b == 0x93 || b == 0xB3) base = 'o'; // Ó ó
            else if (b == 0x92 || b == 0xB2) base = 'o'; // Ò ò
            else if (b == 0x94 || b == 0xB4) base = 'o'; // Ô ô
            else if (b == 0x95 || b == 0xB5) base = 'o'; // Õ õ
            else if (b == 0x9A || b == 0xBA) base = 'u'; // Ú ú
            else if (b == 0x99 || b == 0xB9) base = 'u'; // Ù ù
            else if (b == 0x9B || b == 0xBB) base = 'u'; // Û û
            else if (b == 0x87 || b == 0xA7) base = 'c'; // Ç ç
            else if (b == 0x91 || b == 0xB1) base = 'n'; // Ñ ñ

            if (base) {
                *d++ = base; // substitui 2 bytes por 1
                s += 2;
                continue;
            }
        }
        *d++ = *s++; // copia byte normal
    }
    *d = '\0';
}

char converter_minusculas(char c) {
    return tolower((unsigned char)c);
}

char remover_pontuacao(char c) {
    if(isalnum((unsigned char)c) || c == ' '){
        return c;
    }
    return ' ';
}

void remover_espacos_duplicados(char *str) {
    char *destino = str;
    char *origem = str;
    int espaco_anterior = 0;

    while (*origem) {
        if (*origem == ' ') {
            if (!espaco_anterior) {
                *destino++ = ' ';
                espaco_anterior = 1;
            }
        } else {
            *destino++ = *origem;
            espaco_anterior = 0;
        }
        origem++;
    }
    *destino = '\0';

    // Remove espaço no início se existir
    if (str[0] == ' ') {
        memmove(str, str + 1, strlen(str));
    }

    int len = strlen(str);
    while (len > 0 && str[len - 1] == ' ') {
        str[--len] = '\0';
    }
}

void tokenizar(char *entrada, ListaTokens *tokens) {
    char *copia = strdup(entrada);
    if (!copia) return;

    tokens->quantidade = 0;
    char *tok = strtok(copia, " ");
    while(tok && tokens->quantidade < MAX_DADOS) {
        strncpy(tokens->palavras[tokens->quantidade], tok, TAM_DADO - 1);
        tokens->palavras[tokens->quantidade][TAM_DADO - 1] = '\0';
        tokens->quantidade++;
        tok = strtok(NULL, " ");
    }
    free(copia);
}

void exibir_resultados(NoABB *raiz, RegProcessados *bd){
    if (raiz == NULL) return;

    exibir_resultados(raiz->dir, bd);

    printf("Documento: %-30s | Score: %.0f\n",
           bd->documentos[raiz->id_doc].nome_documento,
           raiz->score);

    exibir_resultados(raiz->esq, bd);
}

void exibir_dicionario(Dicionario *dicionario, int max_vocab){
    printf("\n ---- Vocabulário Global ----\n");
    for(int i = 0; i < max_vocab; i++){
        if(dicionario[i].lema != NULL){
            printf("ID: %-5d | Palavra: %s\n",
                   dicionario[i].id,
                   dicionario[i].lema);
        }
    }

    printf("-----------------------------\n");
}

void exibir_base_dados(RegProcessados *bd, Dicionario *dicionario){
    printf("\n---- Base de Dados de Documentos Processados ----\n");
    for(int i = 0; i < bd->total_documents; i++){
        exibir_lista(
            &bd->documentos[i].lista_docs, 
            bd->documentos[i].nome_documento, 
            dicionario);
    }
    printf("-----------------------------------------------\n");
}


/* Definição da função central de processamento / consulta e Produto Escalar ------------------------ */

float produto_escalar(ListaDocs *consulta,ListaDocs *documentos){
    //1.Função para calcular o score final por meio do produto escalar
    float score = 0;
    NoDoc *query = consulta->head;
    NoDoc *document = documentos->head;
    //Para tanto foi percorer e verificar quando ambos batem com o ID para ocorrer o Produto Escalar

    //Fórmula:  Score = Σ (freq_consulta × freq_documento)

    while(query!=NULL && document!=NULL && query->id!=-1 && document->id!=-1){
            // ------ Três coisas podem acontecer -----
            //1. O ID bate ( termo aparece em ambas) e ocorre a multiplicação das frequencias e soma-se ao score. Ambos avançam
        if(query->id == document->id){
            score += (query->frequencia * document->frequencia);
            query = query->prox;
            document = document->prox;
        }else if(query->id < document->id){ //2. O ID da consulta eh menor que a do documento. A consulta avança
            query = query->prox;
        }else{
            document = document->prox;  //3. O ID do documento eh menor, logo o documento avança
        }
    }
    return score;
}

void consultar(char *query, Tabela *th, RegProcessados *bd){
    char *texto = copiar_string(query);

    // 1. Pré-processamento da query
    remover_acentos(texto);
    int tam = strlen(texto);
    for(int i = 0; i < tam; i++){
        texto[i] = converter_minusculas(texto[i]);
        texto[i] = remover_pontuacao(texto[i]);
    }
    remover_espacos_duplicados(texto);

    ListaTokens tokens_query;
    tokens_query.quantidade = 0;
    tokenizar(texto, &tokens_query);

    // Criação da Lista Temporária
    ListaDocs lista_query;
    inicializar_lista(&lista_query);

    for(int j = 0; j < tokens_query.quantidade; j++){
        int id_palavra = verificar_tabela(th, tokens_query.palavras[j]);
        if(id_palavra != 0){
            // Insere na lista ordenada e acumula a frequência
            atualizar_lista(&lista_query, id_palavra, 1);
        }
    }
    // --------------------------------------------------------------------

    ABB arvore_resultados;
    arvore_resultados.raiz = NULL;

    // 2. Cálculo de similaridade usando o Produto Escalar
    for(int i = 0; i < bd->total_documents; i++){

        // Passamos a lista da query e a lista do documento atual
        float score = produto_escalar(&lista_query, &bd->documentos[i].lista_docs);
        // --------------------------------------------------------------

        if(score > 0){
            inserir_abb(&arvore_resultados, i, score);
        }
    }

    // 3. Exibição dos resultados
    printf("\n---- Resultados da consulta ----\n");
    if(arvore_resultados.raiz == NULL){
        printf("Nenhum documento encontrado.\n");
    } else {
        exibir_resultados(arvore_resultados.raiz, bd);
    }
    printf("--------------------------------\n");

    free(texto);
    liberar_abb(arvore_resultados.raiz);

    // Para evitar o gasto desnecessário da memória, limpo a memória utilizada da lista de consulta, para não haver gastos desnecessários
    liberar_listaDoc(lista_query.head);
}

void processar(FilaDocs *fila, ListaTokens *tokens, Historico *pilha, Tabela *th, int *id, RegProcessados *bd, Dicionario *dicionario) {
    while(!fila_vazia(fila)) {

        if(bd->total_documents >= MAX_DOCS){
            printf("ERRO: limite maximo de %d documentos atingido.\n", MAX_DOCS);
            break;
        }

        tokens->quantidade = 0;

        char *texto = ler_arquivo(fila->head->doc);
        if(!texto) {
            printf("ERRO: Nao foi possivel abrir o arquivo '%s'\n", fila->head->doc);
            dequeue(fila);
            continue;
        }

        // empilhamento 1: texto original
        push(pilha, texto);

        remover_acentos(texto);
        int tam = strlen(texto);
        for(int i = 0; i < tam; i++){
            texto[i] = converter_minusculas(texto[i]);
            texto[i] = remover_pontuacao(texto[i]);
        }
        remover_espacos_duplicados(texto);

        // empilhamento 2: texto após tratamento de acentos, pontuação e caixa
        push(pilha, texto);

        tokenizar(texto, tokens);

        char estado_tokens[10000];
        strcpy(estado_tokens, "[");
        for(int i = 0; i < tokens->quantidade; i++){
            strcat(estado_tokens, "\"");
            strcat(estado_tokens, tokens->palavras[i]);
            strcat(estado_tokens, "\"");
            if(i < tokens->quantidade - 1) strcat(estado_tokens, ",");
        }
        strcat(estado_tokens, "]");

        // empilhamento 3: tokens antes de remover duplicados adjacentes
        push(pilha, estado_tokens);

        // Construção da base de dados
        int doc_atual = bd->total_documents;
        strcpy(bd->documentos[doc_atual].nome_documento, fila->head->doc);
        inicializar_lista(&bd->documentos[doc_atual].lista_docs);

        for(int i = 0; i < tokens->quantidade; i++){
            int id_palavra = verificar_tabela(th, tokens->palavras[i]);
            if(id_palavra == 0){

                if(*id >= MAX_VOCAB){
                    printf("ERRO: limite de vocabulario (%d) atingido.\n", MAX_VOCAB);
                    continue;
                }

                inserir_tabela(th, tokens->palavras[i], (*id));
                inserir_dicionario(dicionario, (*id), tokens->palavras[i]);

                id_palavra = (*id);
                (*id)++;
            }
            atualizar_lista(&bd->documentos[doc_atual].lista_docs, id_palavra, 1);
        }
        bd->total_documents++;

        // remove duplicados adjacentes
        remover_duplicados_adjacentes(tokens, 0);

        // Construção do estado final para empilhamento
        char aux[10000];
        strcpy(aux, "[");
        for(int i = 0; i < tokens->quantidade; i++){
            strcat(aux, "\"");
            strcat(aux, tokens->palavras[i]);
            strcat(aux, "\"");
            if(i < tokens->quantidade - 1) strcat(aux, ",");
        }
        strcat(aux, "]");

        // empilhamento 4: tokens sem duplicados adjacentes
        push(pilha, aux);

        free(texto);
        dequeue(fila);
    }
}

/* Dedinição da função main do programa ------------------------------------------ */

int main() {
    FilaDocs fila;
    inicializar_fila(&fila);

    Historico pilha;
    inicializar_pilha(&pilha);

    Dicionario dicionario[MAX_VOCAB]; // Vetor de dicionário para armazenar os tokens e seus IDs
    inicializar_dicionario(dicionario, MAX_VOCAB);

    Tabela *th = criar_tabela(TAM_HASH);
    int idTh_Global = 1; //Contador global do id que será inserido na tabela hash!

    RegProcessados *bd = inicializar_processados();

    ListaTokens tokens;
    tokens.quantidade = 0;

    char nome_arquivo[TAM_NOME];
    char query[256];
    char entrada[32];
    int opcao;

    do {
        printf("\nSelecione a opcao:\n");
        printf("  1. Inserir arquivo na fila.\n");
        printf("  2. Processar arquivos na fila.\n");
        printf("  3. Exibir historico.\n");
        printf("  4. Exibir vocabulário global.\n");
        printf("  5. Realizar consulta.\n");
        printf("  6. Exibir documentos processados.\n");
        printf("  7. Sair.\n");

        printf("Opcao: ");
        if (!fgets(entrada, sizeof(entrada), stdin)) {
            printf("Erro na leitura da opcao. Encerrando.\n");
            break;
        }
        opcao = atoi(entrada);

        switch (opcao) {
            case 1:
                char apenas_nome[TAM_NOME + sizeof(PASTA_ARQUIVOS)];

                printf("Nome do arquivo (ex: doc.txt): ");
                fgets(apenas_nome, TAM_NOME - strlen(PASTA_ARQUIVOS), stdin);
                apenas_nome[strcspn(apenas_nome, "\n")] = '\0';

                if (strlen(apenas_nome) > 0) {
                    snprintf(nome_arquivo, sizeof(nome_arquivo),
                        "%s%.*s", PASTA_ARQUIVOS,
                        (int)(sizeof(nome_arquivo) - strlen(PASTA_ARQUIVOS) - 1),
                        apenas_nome);
                    
                    enqueue(&fila, nome_arquivo);
                    printf("'%s' inserido na fila.\n", nome_arquivo);
                } else {
                    printf("Nome invalido.\n");
                }
                break;

            case 2:
                if (fila_vazia(&fila)) {
                    printf("A fila esta vazia.\n");
                } else {
                    processar(&fila, &tokens, &pilha, th, &idTh_Global, bd, dicionario);
                }
                break;

            case 3:
                exibir_historico(&pilha);
                break;

            case 4:
                exibir_dicionario(dicionario, MAX_VOCAB);
                break;

            case 5:
                if (bd->total_documents == 0) {
                    printf("Nenhum documento processado. Por favor, processe arquivos antes de realizar consultas.\n");
                } else {
                    printf("Digite a query: ");
                    fgets(query, sizeof(query), stdin);
                    query[strcspn(query, "\n")] = '\0';
                    consultar(query, th, bd);
                }
                break;

            case 6:
                exibir_base_dados(bd, dicionario);
                break;
            
            case 7:
                printf("Encerrando o programa. Obrigado por usar o Tokentron!\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 7);

    while(!fila_vazia(&fila)){
        dequeue(&fila);
    }

    liberar_historico(&pilha);
    liberar_hash(th);
    liberar_dicionario(dicionario, MAX_VOCAB);
    liberar_base_dados(bd);

    return 0;
}