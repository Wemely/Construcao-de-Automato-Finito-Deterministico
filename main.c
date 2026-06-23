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
    
    // inicialização do AFND
    iniciaAutomato(&afnd);
    printf("LFA - Leitura no arquivo: %s\n", arquivo);
    carregarArquivo(arquivo, &afnd);

    
    imprimirTabela(&afnd, "AFND Inicial"); // motra o afnd antes das mudancas de determinização

    // faz a determinização
    determinizar(&afnd, &afd);
    // tira os estados Inalcancaveis
    removerInalcancaveis(&afd);
    // tira os estados mortos
    removerMortos(&afd);
    // imprime a tabela depois desses processos 
    imprimirTabela(&afd, "AFD - Detrminizado e sem estados inalcancaveis e mortos");

    // coloca os estado de erro (Como Estado Final)
    adicionarEstadoErro(&afd);
    imprimirTabela(&afd, "AFD - Com estado de erro");

    return 0;
}