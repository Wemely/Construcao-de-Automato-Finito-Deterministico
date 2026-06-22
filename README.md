# Relatório Técnico: Projeto de Linguagens Formais e Autômatos (LFA)

## 1. Introdução

Este projeto consiste na implementação de uma aplicação em linguagem C capaz de gerar um Autômato Finito Determinístico (AFD) a partir de um arquivo contendo tokens e Gramáticas Regulares (GR) em notação BNF. O programa constrói inicialmente um Autômato Finito Não Determinístico (AFND) e, em seguida, realiza sua determinização, remoção de estados inalcançáveis e mortos, além da criação de um estado de erro.

## 2. Estrutura do Projeto

Para maior clareza e coesão, a estrutura do projeto foi consolidada em três arquivos `.c` principais e um arquivo de cabeçalho, além do `main.c` e `Makefile`:

- **`automato.h`**: Define as estruturas de dados fundamentais para representar autômatos (estados, transições) e declara todas as funções públicas utilizadas no projeto, incluindo utilitários, processamento, determinização e minimização. Isso centraliza as definições e interfaces.
- **`automato.c`**: Contém as implementações das funções de manipulação de autômatos (inicialização, adição de estados e transições, gerenciamento do alfabeto) e funções utilitárias como `tiraEspaco` para tratamento de strings. Inclui também a função `imprimirTabela` para visualização tabular dos autômatos.
- **`processamento.c`**: Responsável pela leitura e interpretação do arquivo de entrada. Este módulo processa tanto tokens quanto Gramáticas Regulares em BNF, construindo o AFND inicial. A lógica de não reuso de estados internos, exceto o estado inicial, é aplicada aqui.
- **`determinizacao.c`**: Agrupa as implementações dos algoritmos de transformação do autômato: determinização (algoritmo dos subconjuntos), remoção de estados inalcançáveis, remoção de estados mortos e a adição do estado de erro (agora definido como um estado final).
- **`main.c`**: O ponto de entrada da aplicação, que orquestra a sequência de operações: carga do arquivo, geração do AFND, determinização, minimização e adição do estado de erro, exibindo o autômato em cada etapa.
- **`Makefile`** Responsável pela compilação do projeto.

## 3. Construção do AFND

A fase de construção do AFND é crucial e segue rigorosamente a regra de **não reuso de estados internos**, conforme ilustrado na imagem fornecida. O `processamento.c` é o módulo encarregado dessa tarefa:

- **Tokens**: Para cada caractere de um token (ex: 
se`), um novo estado é criado para cada transição. O estado inicial (estado 0) é o único compartilhado entre diferentes tokens ou gramáticas. Isso garante que cada token tenha um caminho único e distinto no AFND.

- **Gramáticas Regulares (GRs)**: As produções em notação BNF (ex: `<S> ::= a<A> | e<A> | i<A> | o<A> | u<A>`) são processadas da seguinte forma:
    - **Variáveis Não Terminais**: Cada variável não terminal (ex: `<S>`, `<A>`) é mapeada para um estado único no autômato. Se a variável já foi encontrada, seu estado existente é reutilizado; caso contrário, um novo estado é criado.
    - **Produções `Terminal<Variável>`**: Uma produção como `a<A>` significa que, a partir do estado correspondente à variável da esquerda (ex: `<S>`), há uma transição com o símbolo `a` para o estado correspondente à variável `<A>`.
    - **Produções `Terminal`**: Uma produção como `a` (terminal sozinho) indica que, a partir do estado da variável da esquerda, há uma transição com o símbolo `a` para um **novo estado final**.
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

Após a minimização é criado um estado de erro.

Todas as transições inexistentes passam a apontar para esse estado, que também possui transições para si mesmo para todos os símbolos do alfabeto, garantindo que o AFD fique completo.

## 7. Conclusão

O projeto implementa todas as etapas solicitadas: construção do AFND, determinização, remoção de estados inalcançáveis, remoção de estados mortos e criação do estado de erro. A implementação é modular, organizada em diferentes arquivos e permite visualizar a evolução do autômato em cada etapa da execução.
