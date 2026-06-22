/*
Trabalho Final     
GEX1218 - LINGUAGENS FORMAIS E AUTÔMATOS - 2026/01

Nome: Wemely Barreto e Ana Luiza Scatolon
Matricula: 20240008468, 20240012863
*/

/*
    Para Rodar 
    make clean
    make 
    ./Projeto-LFA entada.txt
*/

#include "automato.h"


int main(int argc, char *argv[]) {
    const char *arquivo = "entrada.txt";
    
    if (argc > 1) {
        arquivo = argv[1];
    }

    Automato afnd, afd;
    
    // Passo 1: Inicialização e Carga do AFND
    iniciaAutomato(&afnd);
    printf("LFA - Iniciando processamento do arquivo: %s\n", arquivo);
    carregarArquivo(arquivo, &afnd);

    
    imprimirTabela(&afnd, "AFND GERADO");

    // Passo 2: Determinização
    determinizar(&afnd, &afd);
    //imprimirTabela(&afd, "AFD DETERMINIZADO");

    // Passo 3: Remoção de Estados Inalcançáveis
    removerInalcancaveis(&afd);
    //imprimirTabela(&afd, "AFD SEM ESTADOS INALCANÇÁVEIS");

    // Passo 4: Remoção de Estados Mortos
    removerMortos(&afd);
    //imprimirTabela(&afd, "AFD SEM ESTADOS MORTOS");

    // Passo 5: Adição do Estado de Erro (Como Estado Final)
    adicionarEstadoErro(&afd);
    imprimirTabela(&afd, "AFD FINAL COM ESTADO DE ERRO ");

    return 0;
}
