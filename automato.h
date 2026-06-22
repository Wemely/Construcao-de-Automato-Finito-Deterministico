#ifndef AUTOMATO_H
#define AUTOMATO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_ESTADOS 500 //  Limite de estados no autômato
#define MAX_TRANSICOES 100 // Limite de transições por estado
#define MAX_SIMBOLOS 128  //  Tamanho do alfabeto (ASCII)
#define MAX_LINHA 256

typedef struct {
    char simbolo; // Caractere que dispara a transição
    int destino;  // ID do estado para onde o autômato vai
} Transicao;

typedef struct {
    int id;  // Identificador único do estado
    bool final;  // indicando se é um estado de aceitação
    int qtdTransicoes;   // Contador de transições saindo deste estado
    Transicao transicoes[MAX_TRANSICOES];  //  Array de transições
    int subconjunto[MAX_ESTADOS];  //  Para o AFD, armazena quais IDs do AFND este estado representa
    int qtdSubconjunto;  // Quantidade de estados no subconjunto
} Estado;

typedef struct {
    Estado estados[MAX_ESTADOS];  // Array contendo todos os estados
    int qtdEstados;  // Contador total de estados
    int estadoInicial;  // ID do estado onde o processamento começa
    char alfabeto[MAX_SIMBOLOS];  // Caracteres únicos encontrados na entrada
    int qtdSimbolos;  // Tamanho do alfabeto
} Automato;

// Funções de manipulação do Autômato
void iniciaAutomato(Automato *a);
int adicionarEstado(Automato *a, bool ehFinal);
void adicionarTransicao(Automato *a, int origem, int destino, char simbolo);
void adicionarSimboloAlfabeto(Automato *a, char simbolo);
void imprimirTabela(Automato *a, const char *titulo);

// Funções de Processamento
void carregarArquivo(const char *arquivo, Automato *afnd);
void processarToken(char *token, Automato *afnd);
void processarGramatica(char *linha, Automato *afnd);

// Funções de Determinização
void determinizar(Automato *afnd, Automato *afd);
void removerInalcancaveis(Automato *a);
void removerMortos(Automato *a);
void adicionarEstadoErro(Automato *a);

void tiraEspaco(char *str);

#endif
