#ifndef KLOTSKI_H
#define KLOTSKI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10

/* Representa o estado do tabuleiro */
typedef struct {
    int rows;                          /* número de linhas usadas */
    int cols;                          /* número de colunas usadas */
    char cells[MAX_ROWS][MAX_COLS];    /* matriz de caracteres do tabuleiro */
} BoardState;

/* Configuração completa do jogo: estado inicial e alvo */
typedef struct {
    BoardState initial;  /* primeira matriz lida do arquivo */
    BoardState target;   /* segunda matriz lida do arquivo */
} GameConfig;

/* Nó da árvore de busca */
typedef struct SearchNode {
    BoardState state;
    struct SearchNode *parent;
    char move_desc[32];
} SearchNode;

/* Estrutura simples para armazenar estados visitados */
typedef struct {
    BoardState *states;
    int count;
    int capacity;
} VisitedSet;

/* Códigos de retorno da função de parsing */
typedef enum {
    PARSE_OK = 0,
    PARSE_ERR_OPEN_FILE,
    PARSE_ERR_TOO_MANY_ROWS,
    PARSE_ERR_TOO_MANY_COLS,
    PARSE_ERR_INCONSISTENT_ROW,
    PARSE_ERR_EMPTY_BOARD,
    PARSE_ERR_MISSING_TARGET
} ParseResult;

/* Nova assinatura: lê inicial + alvo */
ParseResult parse_input(const char *filepath, GameConfig *out_config);

#endif /* KLOTSKI_H */

