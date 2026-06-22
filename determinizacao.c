#include "automato.h"

// funcao auxiliares para manipulação de subconjuntos na determinizacao 

// Ordena os estados de um subconjunto em ordem crescente
void ordenarSubconjunto(int *sub, int qtd) {
    for (int i = 0; i < qtd - 1; i++) {
        for (int j = i + 1; j < qtd; j++) {
            if (sub[i] > sub[j]) {
                int temp = sub[i];
                sub[i] = sub[j];
                sub[j] = temp;
            }
        }
    }
}

// Compara dois subconjuntos
bool subconjuntosIguais(int *s1, int q1, int *s2, int q2) {
    if (q1 != q2) return false;
    for (int i = 0; i < q1; i++) if (s1[i] != s2[i]){
        return false;
    }
    return true; // todos os elementos são iguais
}

// procura no AFD um estado que possua exatamente o subconjunto informado
int buscarEstadoPorSubconjunto(Automato *afd, int *sub, int qtd) {
    for (int i = 0; i < afd->qtdEstados; i++) {
        if (subconjuntosIguais(afd->estados[i].subconjunto, afd->estados[i].qtdSubconjunto, sub, qtd)){
             return i;
        }
    }
    return -1;
}

// converte o AFND em um AFD onde cada estado representa um grupo de estados do AFND, utilizando o algoritmo dos subconjuntos.
void determinizar(Automato *afnd, Automato *afd) {
    iniciaAutomato(afd);
    memcpy(afd->alfabeto, afnd->alfabeto, sizeof(afnd->alfabeto)); // copia todo o alfabeto do AFND para o novo AFD
    afd->qtdSimbolos = afnd->qtdSimbolos;

    // o primeiro estado do AFD é o conjunto com apenas o estado inicial do AFND
    int idInicial = adicionarEstado(afd, afnd->estados[afnd->estadoInicial].final);
    afd->estados[idInicial].subconjunto[0] = afnd->estadoInicial;
    afd->estados[idInicial].qtdSubconjunto = 1; // tem apenas um estado dentro do conjunto

    int processados = 0;
    while (processados < afd->qtdEstados) {
        for (int i = 0; i < afd->qtdSimbolos; i++) {
            char simbolo = afd->alfabeto[i];
            int novoSub[MAX_ESTADOS], qtdNovos = 0;

            // percorre todos os estados do AFND que estao dentro do estado atual do AFD
            for (int j = 0; j < afd->estados[processados].qtdSubconjunto; j++) {
                int idAfnd = afd->estados[processados].subconjunto[j];
                for (int k = 0; k < afnd->estados[idAfnd].qtdTransicoes; k++) { // vai em todas as transicoes do estado atual

                    if (afnd->estados[idAfnd].transicoes[k].simbolo == simbolo) {
                        int dest = afnd->estados[idAfnd].transicoes[k].destino;
                        bool existe = false; // impede estados repetidos
                        for(int m=0; m<qtdNovos; m++) {
                            if(novoSub[m] == dest){
                                existe = true;
                            }
                        }       
                        if(!existe) {
                            novoSub[qtdNovos++] = dest;
                        }
                    }
                }
            }

            if (qtdNovos > 0) {
                ordenarSubconjunto(novoSub, qtdNovos);
                int idDestino = buscarEstadoPorSubconjunto(afd, novoSub, qtdNovos);
                if (idDestino == -1) { // se nao existe cria um novo estado
                    bool ehFinal = false;
                    for(int n=0; n<qtdNovos; n++) {
                        if(afnd->estados[novoSub[n]].final) {
                            ehFinal = true;
                        }
                    }        
                    idDestino = adicionarEstado(afd, ehFinal);
                    afd->estados[idDestino].qtdSubconjunto = qtdNovos;
                    memcpy(afd->estados[idDestino].subconjunto, novoSub, sizeof(int) * qtdNovos);
                }
                adicionarTransicao(afd, processados, idDestino, simbolo); // cria as transições doestado atual e o destino
            }
        }
        processados++;
    }
}

// remove estados que nao podem ser alcanaados a partir do estado inicial 
void removerInalcancaveis(Automato *a) {
    if (a->qtdEstados == 0){
        return;
    }
    bool alcancaveis[MAX_ESTADOS] = {false};     // marca quais estados foram encontrados
    int fila[MAX_ESTADOS], frente = 0, tras = 0;
    
    // comeca pelo estado inicial
    fila[tras++] = a->estadoInicial;
    alcancaveis[a->estadoInicial] = true;
    
    while (frente < tras) {
        int atual = fila[frente++]; // tira o primeiro da fila
        for (int i = 0; i < a->estados[atual].qtdTransicoes; i++) {
            int dest = a->estados[atual].transicoes[i].destino;
            if (!alcancaveis[dest]) {
                alcancaveis[dest] = true;
                fila[tras++] = dest;
            }
        }
    }
    
    // remapeamento e reconstrução do autômato, com apenas os estados alcancaveis
    int novoId[MAX_ESTADOS];
    Automato novo;
    iniciaAutomato(&novo);
    memcpy(novo.alfabeto, a->alfabeto, sizeof(a->alfabeto)); // copia o alfabeto
    novo.qtdSimbolos = a->qtdSimbolos;

    for (int i = 0; i < a->qtdEstados; i++) { // copia apenas os estados alcancaveis
        if (alcancaveis[i]) {
            novoId[i] = adicionarEstado(&novo, a->estados[i].final);
            novo.estados[novoId[i]].qtdSubconjunto = a->estados[i].qtdSubconjunto;
            memcpy(novo.estados[novoId[i]].subconjunto, a->estados[i].subconjunto, sizeof(int) * a->estados[i].qtdSubconjunto);
        }
    }
    for (int i = 0; i < a->qtdEstados; i++) { // copia somente as transicoes entre estados alcancaveis

        if (alcancaveis[i]) {
            for (int j = 0; j < a->estados[i].qtdTransicoes; j++) {
                adicionarTransicao(&novo, novoId[i], novoId[a->estados[i].transicoes[j].destino], a->estados[i].transicoes[j].simbolo);
            }
        }
    }
    *a = novo;
}

// remove estados que não conseguem chegar a nenhum estado final 
void removerMortos(Automato *a) {
    if (a->qtdEstados == 0) {
        return;
    }    
    bool vivos[MAX_ESTADOS] = {false}; // vetor que indica quais estados sao vivo
    int fila[MAX_ESTADOS], frente = 0, tras = 0;
    
    for (int i = 0; i < a->qtdEstados; i++){ 
        if (a->estados[i].final) { 
            vivos[i] = true; 
            fila[tras++] = i;  // coloca na fila para iniciar a busca reversa
        }
    }
    while (frente < tras) { // tem estado na fila
        int atual = fila[frente++];
        for (int i = 0; i < a->qtdEstados; i++) { // percorre todos os estados
            if (!vivos[i]) {
                for (int j = 0; j < a->estados[i].qtdTransicoes; j++) {
                    if (a->estados[i].transicoes[j].destino == atual) {
                        vivos[i] = true;
                        fila[tras++] = i;
                        break;
                    }
                }
            }
        }
    }
    
    // cria um novo automato so com estados vivos
    int novoId[MAX_ESTADOS];
    Automato novo;
    iniciaAutomato(&novo);
    memcpy(novo.alfabeto, a->alfabeto, sizeof(a->alfabeto));
    novo.qtdSimbolos = a->qtdSimbolos;

    for (int i = 0; i < a->qtdEstados; i++) { // copia somente os estados vivos
        if (vivos[i]) {
            novoId[i] = adicionarEstado(&novo, a->estados[i].final);
            novo.estados[novoId[i]].qtdSubconjunto = a->estados[i].qtdSubconjunto;
            memcpy(novo.estados[novoId[i]].subconjunto, a->estados[i].subconjunto, sizeof(int) * a->estados[i].qtdSubconjunto);
        }
    }
    for (int i = 0; i < a->qtdEstados; i++) { // copia somente as transicoes entre estados vivos
        if (vivos[i]) {
            for (int j = 0; j < a->estados[i].qtdTransicoes; j++) { // so copia se o destino se estiver vivo
                if (vivos[a->estados[i].transicoes[j].destino]) {
                    adicionarTransicao(&novo, novoId[i], novoId[a->estados[i].transicoes[j].destino], a->estados[i].transicoes[j].simbolo);
                }
            }
        }
    }
    *a = novo;   // substitui o automato antigo
}


 // Todas as transições ausentes apontarão para ele
void adicionarEstadoErro(Automato *a) {
    // adiciona o estado de erro como FINAL
    int idErro = adicionarEstado(a, true); 
    
    // o estado de erro transita para si mesmo em todos os símbolos do alfabeto
    for (int i = 0; i < a->qtdSimbolos; i++) {
        adicionarTransicao(a, idErro, idErro, a->alfabeto[i]);
    }
    
    // para todos os outros estados, preenche as lacunas com o estado de erro
    int qtdOriginal = a->qtdEstados - 1; 
    for (int i = 0; i < qtdOriginal; i++) {
        for (int j = 0; j < a->qtdSimbolos; j++) {
            char s = a->alfabeto[j];
            bool tem = false;
            for (int k = 0; k < a->estados[i].qtdTransicoes; k++) {  // procura se o estado já possui uma transição utilizando esse símbolo
                if (a->estados[i].transicoes[k].simbolo == s) { 
                    tem = true; 
                    break; 
                }
            }
            if (!tem){// Caso não exista transição
                adicionarTransicao(a, i, idErro, s);
            }    
        }
    }
}
