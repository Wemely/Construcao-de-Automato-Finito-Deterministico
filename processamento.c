#define _POSIX_C_SOURCE 200809L
#include "automato.h"

// Estrutura auxiliar para mapear nomes de variáveis BNF para IDs de estados 
typedef struct {
    char nome[50];
    int estadoId;
} MapaEstado;

MapaEstado mapa[MAX_ESTADOS];
int qtdMapa = 0;

//  Busca um estado pelo nome da variável BNF ou cria um novo se não existir 
int obterOuCriarEstado(Automato *afnd, const char *nome) {
    for (int i = 0; i < qtdMapa; i++) {
        if (strcmp(mapa[i].nome, nome) == 0){ 
            return mapa[i].estadoId;
        }    
    }
    // Cria um novo estado no autômato
    int id = adicionarEstado(afnd, false);
    strcpy(mapa[qtdMapa].nome, nome);
    mapa[qtdMapa].estadoId = id;
    qtdMapa++;
    return id;
}

//  Lê o arquivo e decide se processa como Token ou como Gramática Regular 
void carregarArquivo(const char *arquivo, Automato *afnd) {
    
    FILE *f = fopen(arquivo, "r");
    if (f == NULL) {
        printf("ERRO ao abrir o arquivo\n");
        exit(1);
    }

    // O estado inicial 'S' é sempre o primeiro mapeado para gramáticas
    obterOuCriarEstado(afnd, "S");

    char linha[MAX_LINHA];  // vetor que armazenara cada linha lida do arquivo
    while (fgets(linha, sizeof(linha), f)) {
        tiraEspaco(linha);
        if (strlen(linha) == 0){
             continue;
        }

        // Se começar com '<', tratamos como Gramática Regular BNF
        if (linha[0] == '<') {
            processarGramatica(linha, afnd);
        } else {
            // Caso contrário, tratamos como um Token (palavra reservada)
            processarToken(linha, afnd);
        }
    }
    fclose(f);
}

//Implementa a regra de Tokens: 
//Cada token gera um caminho exclusivo, exceto pelo estado inicial.
 
void processarToken(char *token, Automato *afnd) {
    int atual = afnd->estadoInicial;
    int tam = strlen(token);
    for (int i = 0; i < tam; i++) {
        // Cada símbolo do token leva a um NOVO estado (sem reuso interno)
        int proximo = adicionarEstado(afnd, (i == tam - 1));
        adicionarTransicao(afnd, atual, proximo, token[i]);
        atual = proximo;
    }
}

// Implementa a regra de Gramáticas:
// Suporta produções do tipo <S> ::= a<A> | b | ε
void processarGramatica(char *linha, Automato *afnd) {
    char *saveptr1, *saveptr2;  // Ponteiros utilizados para manter o controle das divisões
    char *copia = strdup(linha);
    char *esq = strtok_r(copia, "::=", &saveptr1);
    char *dir = strtok_r(NULL, "::=", &saveptr1); // Obtém tudo que está depois do "::="
    
    if (!esq || !dir) { // a produção está inválida
        free(copia);
        return;
    }
    
    tiraEspaco(esq);
    char nomeVar[50];
    sscanf(esq, "<%[^>]>", nomeVar);
    int estadoOrigem = obterOuCriarEstado(afnd, nomeVar);
    
    char *producao = strtok_r(dir, "|", &saveptr2);
    while (producao) {
        tiraEspaco(producao);
        
        // Caso Epsilon: torna o estado de origem final
        if (strcmp(producao, "ε") == 0 || strcmp(producao, "EPSILON") == 0) {
            afnd->estados[estadoOrigem].final = true;

        } else {
            char simbolo; // armazenara o terminal da produção
            char proxVar[50]; // armazenara a próxima variável da gramática
            
            // Caso: a<A> (Terminal seguido de Variável)
            if (sscanf(producao, "%c<%[^>]>", &simbolo, proxVar) == 2) {
                int estadoDestino = obterOuCriarEstado(afnd, proxVar);
                adicionarTransicao(afnd, estadoOrigem, estadoDestino, simbolo);
            } 
            // Caso: a (Apenas Terminal)
            else if (strlen(producao) == 1) {
                simbolo = producao[0];
                // Terminal sozinho leva a um novo estado final
                int estadoFinal = adicionarEstado(afnd, true);
                adicionarTransicao(afnd, estadoOrigem, estadoFinal, simbolo);
            }
        }
        producao = strtok_r(NULL, "|", &saveptr2); // Obtém a próxima produção separada por '|'
    }
    free(copia);
}
