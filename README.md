# Projeto de Linguagens Formais e Autômatos (LFA) : Construção de um AFD

## 1. Introdução

Este projeto faz a implementação de uma aplicação em linguagem C capaz de gerar um Autômato Finito Determinístico (AFD) a partir de um arquivo contendo tokens e Gramáticas Regulares (GR) em notação BNF. O programa constrói inicialmente um Autômato Finito Não Determinístico (AFND) e, em seguida, realiza sua determinização, remoção de estados inalcançáveis e mortos, além da criação de um estado de erro.

## 2. Estrutura do Projeto

A estrutura do projeto foi dividida em três arquivos `.c` principais e um arquivo de cabeçalho, além do `main.c` e `Makefile`:

- **`automato.h`**: Define as estruturas de dados fundamentais para representar autômatos (estados, transições) e declara todas as funções públicas utilizadas no projeto.
- **`automato.c`**: Contém as implementações das funções de manipulação de autômatos e funções utilitárias como `tiraEspaco` e a função `imprimirTabela` para visualização tabular dos autômatos.
- **`processamento.c`**: Responsável pela leitura e interpretação do arquivo de entrada. Ele processa tanto tokens quanto Gramáticas Regulares em BNF, construindo o AFND inicial. 
- **`determinizacao.c`**: Junta as implementações dos algoritmos de transformação do autômato: determinização, remoção de estados inalcançáveis, remoção de estados mortos e a adição do estado de erro.
- **`main.c`**: Ele coordena todas as etapas do programa sendo carga do arquivo, geração do AFND, determinização, minimização e adição do estado de erro, exibindo o autômato em cada etapa.
- **`Makefile`** Responsável pela compilação do projeto.

## 3. Construção do AFND

A construção do AFND segue a regra de que apenas o estado inicial é compartilhado, e o `processamento.c` é o módulo encarregado dessa tarefa:

- **Tokens**: Para cada caractere de um token, um novo estado é criado para cada transição. O estado inicial (estado 0) é o único compartilhado entre diferentes tokens ou gramáticas. Isso garante que cada token tenha um caminho único e distinto no AFND.

- **Gramáticas Regulares (GRs)**: As produções em notação BNF são processadas da seguinte forma:
    - **Variáveis Não Terminais**: Cada variável não terminal (ex: `<S>`, `<A>`) é mapeada para um estado único no autômato.
    - **Produções `Terminal<Variável>`**: Uma produção do tipo `a<A>` criam uma transição para o estado da variável.
    - **Produções `Terminal`**: Uma produção como `a`  indica que  há uma transição com o símbolo `a` para um **novo estado final**.
    - **Produções `ε` (Epsilon)**: Uma produção de epsilon (`ε`) torna o estado da variável da esquerda um **estado final**.

Essa abordagem garante que o AFND gerado seja fiel às especificações, permitindo que tokens e GRs coexistam e compartilhem apenas o estado inicial, conforme a imagem de exemplo.

## 4. Determinização

A conversão do AFND para AFD utiliza o algoritmo dos subconjuntos.
Cada estado do AFD representa um conjunto de estados do AFND. Para cada símbolo do alfabeto são calculados os estados alcançáveis, criando novos estados apenas quando o subconjunto ainda não existe. Um estado do AFD é final quando contém pelo menos um estado final do AFND.

## 5. Minimização (Sem Classes de Equivalência)

A minimização foi realizada sem utilizar classes de equivalência, seguindo duas etapas:

### 5.1. Remoção de Estados Inalcançáveis

É realizada uma busca em largura (BFS) a partir do estado inicial. Todos os estados não visitados são removidos do autômato.

### 5.2. Remoção de Estados Mortos

É realizada uma busca reversa a partir dos estados finais. Os estados que não conseguem alcançar nenhum estado final são removidos.

## 6. Estado de Erro

Após a minimização é criado um estado de erro. Todas as transições inexistentes passam a apontar para esse estado, que também possui transições para si mesmo para todos os símbolos do alfabeto, garantindo que o AFD fique completo.
