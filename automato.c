#include "automato.h"

//  inicializa as variaveis do automato 
void iniciaAutomato(Automato *a) {
    a->qtdEstados = 0;
    a->estadoInicial = 0;
    a->qtdSimbolos = 0;
    for (int i = 0; i < MAX_SIMBOLOS; i++) {
        a->alfabeto[i] = 0;
    }
}

// adiciona um novo estado ao automato e retorna o id dele
int adicionarEstado(Automato *a, bool ehFinal) {
    if (a->qtdEstados >= MAX_ESTADOS){ 
        return -1; 
    }
    int id = a->qtdEstados++;
    a->estados[id].id = id;
    a->estados[id].final = ehFinal;
    a->estados[id].qtdTransicoes = 0;
    a->estados[id].qtdSubconjunto = 0;
    return id;
}

//  cria uma transicao entre dois estados com um simbolo especifico
void adicionarTransicao(Automato *a, int origem, int destino, char simbolo) {
    if (origem < 0 || origem >= a->qtdEstados){ 
        return;
    }
    Estado *e = &a->estados[origem];
    if (e->qtdTransicoes < MAX_TRANSICOES) {
        e->transicoes[e->qtdTransicoes].simbolo = simbolo;
        e->transicoes[e->qtdTransicoes].destino = destino;
        e->qtdTransicoes++;
        adicionarSimboloAlfabeto(a, simbolo);
    }
}

//  mantem uma lista de simbolos que tem na linguagem 
void adicionarSimboloAlfabeto(Automato *a, char simbolo) {
    if (simbolo == '\0') { 
        return;
    }
    for (int i = 0; i < a->qtdSimbolos; i++) {
        if (a->alfabeto[i] == simbolo) { 
            return;
        }
    }
    if (a->qtdSimbolos < MAX_SIMBOLOS) {
        a->alfabeto[a->qtdSimbolos++] = simbolo;
    }
}

// remove espacos em branco do inicio e fim de uma string 
void tiraEspaco(char *str) {
    int frase = strlen(str), start = 0 ;
    while(frase > 0 && isspace((unsigned char)str[frase-1])) {
        str[--frase] = '\0';
    }

    while(str[start] && isspace((unsigned char)str[start])) {
        start++;
    }
    if(start > 0) {
        memmove(str, str + start, frase - start + 1);
    }
}

// mosta o automato em tabela 
void imprimirTabela(Automato *a, const char *titulo) {

    printf("\n----------%s----------\n\n", titulo);

    printf("Estado\t|");
    for (int i = 0; i < a->qtdSimbolos; i++) {  // cria uma coluna do símbolo 
        printf("\t%c\t|", a->alfabeto[i]);
    }
    printf("\tFinal\n"); // se e final
    printf("----------------------------------------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < a->qtdEstados; i++) {
        Estado *e = &a->estados[i];    // Ponteiro para o estado atual
        
        // mostra o subconjunto que ele representa, se tiver mais de 1 valor 
        if (e->qtdSubconjunto > 1) {
            printf("{");
            for(int k=0; k<e->qtdSubconjunto; k++) {
                if (k == e->qtdSubconjunto - 1) {
                    printf("%d%s", e->subconjunto[k], ""); // se for o ultimo imprime vazia
                } else {
                    printf("%d%s", e->subconjunto[k], ","); 
                }
            }
            printf("}\t|");
        } else {
            printf("%d\t|", e->id);
        }

        for (int j = 0; j < a->qtdSimbolos; j++) { // coloca os sinbulos do alfabeto que representa nesta estado
            bool primeiro = true; 
            printf("\t");
            bool encontrou = false;  // para ver se tem uma transicao 

            for (int k = 0; k < e->qtdTransicoes; k++) {
                if (e->transicoes[k].simbolo == a->alfabeto[j]) {  // se usa o simbolo atual
                    encontrou = true;
                    int dest = e->transicoes[k].destino;   // id do estado de destino 
                    if (!primeiro) { // pra colocar a virgula 
                        printf(",");
                    }
                    if (a->estados[dest].qtdSubconjunto > 0) {  // mostra como um subconjunto
                        printf("{");
                        for(int m=0; m<a->estados[dest].qtdSubconjunto; m++) {
                        
                            printf("%d", a->estados[dest].subconjunto[m]);      // mostra o valor do subconjunto
                            if (m != a->estados[dest].qtdSubconjunto - 1) {
                                printf(","); 
                            }
                        
                        }
                        printf("}");
                    } else {
                        printf("%d", dest);
                    }
                    primeiro = false;
                }
            }
            if (!encontrou) {
                printf("-");   // sem a transicao colocar isso, e um estado morto/indefinido
            }
            printf("\t|");
        }
        if (e->final) { // coloca se e um estado finalb
            printf("\tSIM\n");
        } else {
            printf("\tNÃO\n");
        }
    }
}
