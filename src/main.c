#include "klotski.h"

int main(void) {
    GameConfig config;

    ParseResult res = parse_input("data/exemplo.txt", &config);
    if (res != PARSE_OK) {
        fprintf(stderr, "Falha ao ler configuração (código %d).\n", res);
        return 1;
    }

    printf("Matriz inicial: %d x %d\n", config.initial.rows, config.initial.cols);
    for (int r = 0; r < config.initial.rows; r++) {
        for (int c = 0; c < config.initial.cols; c++) {
            putchar(config.initial.cells[r][c]);
        }
        putchar('\n');
    }

    printf("\nMatriz alvo: %d x %d\n", config.target.rows, config.target.cols);
    for (int r = 0; r < config.target.rows; r++) {
        for (int c = 0; c < config.target.cols; c++) {
            putchar(config.target.cells[r][c]);
        }
        putchar('\n');
    }

    return 0;
}

