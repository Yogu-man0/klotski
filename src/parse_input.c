#include "klotski.h"

/*
 * Lê um arquivo com DUAS matrizes:
 *
 *  - Primeira matriz  -> out_config->initial
 *  - Comentários/vazios
 *  - Segunda matriz   -> out_config->target
 *
 * Regras:
 *  - Linhas podem conter comentários começando com '#'
 *  - Tudo após '#' é ignorado
 *  - Espaços e tabs são ignorados na definição do tabuleiro
 *  - Cada linha "útil" (após remover comentário e espaços) é uma linha do tabuleiro
 *  - Todas as linhas de UMA mesma matriz devem ter o mesmo número de colunas
 *  - Máx 10x10 (MAX_ROWS x MAX_COLS)
 *
 * Separação entre as matrizes:
 *  - Depois de ler pelo menos uma linha da matriz inicial,
 *    a primeira linha que ficar vazia (após remover comentário e espaços)
 *    é tratada como separador. As próximas linhas úteis vão para a matriz alvo.
 */
ParseResult parse_input(const char *filepath, GameConfig *out_config) {
    FILE *f = fopen(filepath, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro ao abrir arquivo: %s\n", filepath);
        return PARSE_ERR_OPEN_FILE;
    }

    BoardState *initial = &out_config->initial;
    BoardState *target  = &out_config->target;

    /* Inicializa as matrizes com espaços */
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            initial->cells[r][c] = ' ';
            target->cells[r][c]  = ' ';
        }
    }
    initial->rows = 0;
    initial->cols = 0;
    target->rows  = 0;
    target->cols  = 0;

    int row_count_initial = 0;
    int row_count_target  = 0;
    int col_initial = -1;
    int col_target  = -1;

    int reading_initial  = 1;  /* 1 = lendo matriz inicial, 0 = lendo matriz alvo */
    int initial_started  = 0;  /* já leu pelo menos uma linha da inicial? */
    int target_started   = 0;  /* já leu pelo menos uma linha da alvo?   */

    char line[256];

    while (fgets(line, sizeof(line), f) != NULL) {
        /* Remove \n e \r manualmente (sem strpbrk) */
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == '\n' || line[i] == '\r') {
                line[i] = '\0';
                break;
            }
        }

        /* Remove comentário: tudo depois de '#' é ignorado */
        char *hash = strchr(line, '#');
        if (hash != NULL) {
            *hash = '\0';
        }

        /* Monta uma linha só com os caracteres de célula (sem espaços/tabs) */
        char row_buffer[MAX_COLS + 1];
        int row_len = 0;

        for (int i = 0; line[i] != '\0'; i++) {
            char ch = line[i];

            if (ch == ' ' || ch == '\t') {
                continue;
            }

            if (row_len < MAX_COLS) {
                row_buffer[row_len] = ch;
                row_len++;
            } else {
                fprintf(stderr,
                        "Erro: mais de %d colunas detectadas em uma linha.\n",
                        MAX_COLS);
                fclose(f);
                return PARSE_ERR_TOO_MANY_COLS;
            }
        }

        /* Linha vazia (após tirar comentário e espaços) */
        if (row_len == 0) {
            /*
             * Se já começamos a matriz inicial e ainda não começamos a alvo,
             * tratamos a primeira linha vazia/comentário como separador
             * entre as duas matrizes.
             */
            if (reading_initial && initial_started && !target_started) {
                reading_initial = 0;  /* Próximas linhas úteis vão para a matriz alvo */
            }
            continue;
        }

        /* Aqui temos uma linha útil da matriz atual */
        row_buffer[row_len] = '\0';  /* só por segurança, embora não seja usado como string */

        if (reading_initial) {
            /* --- Preenche matriz inicial --- */
            initial_started = 1;

            if (col_initial == -1) {
                col_initial = row_len;  /* primeira linha define o número de colunas */
            } else if (row_len != col_initial) {
                fprintf(stderr,
                        "Erro: linhas com larguras diferentes na matriz inicial "
                        "(%d vs %d).\n",
                        row_len, col_initial);
                fclose(f);
                return PARSE_ERR_INCONSISTENT_ROW;
            }

            if (row_count_initial >= MAX_ROWS) {
                fprintf(stderr,
                        "Erro: mais de %d linhas na matriz inicial.\n",
                        MAX_ROWS);
                fclose(f);
                return PARSE_ERR_TOO_MANY_ROWS;
            }

            for (int c = 0; c < row_len; c++) {
                initial->cells[row_count_initial][c] = row_buffer[c];
            }
            row_count_initial++;

        } else {
            /* --- Preenche matriz alvo (target) --- */
            target_started = 1;

            if (col_target == -1) {
                col_target = row_len;  /* primeira linha da alvo define colunas da alvo */
            } else if (row_len != col_target) {
                fprintf(stderr,
                        "Erro: linhas com larguras diferentes na matriz alvo "
                        "(%d vs %d).\n",
                        row_len, col_target);
                fclose(f);
                return PARSE_ERR_INCONSISTENT_ROW;
            }

            if (row_count_target >= MAX_ROWS) {
                fprintf(stderr,
                        "Erro: mais de %d linhas na matriz alvo.\n",
                        MAX_ROWS);
                fclose(f);
                return PARSE_ERR_TOO_MANY_ROWS;
            }

            for (int c = 0; c < row_len; c++) {
                target->cells[row_count_target][c] = row_buffer[c];
            }
            row_count_target++;
        }
    }

    fclose(f);

    /* Validações finais */

    if (row_count_initial == 0 || col_initial == -1) {
        fprintf(stderr, "Erro: matriz inicial vazia ou ausente no arquivo.\n");
        return PARSE_ERR_EMPTY_BOARD;
    }

    if (row_count_target == 0 || col_target == -1) {
        fprintf(stderr, "Erro: matriz alvo (target) não encontrada no arquivo.\n");
        return PARSE_ERR_MISSING_TARGET;
    }

    initial->rows = row_count_initial;
    initial->cols = col_initial;
    target->rows  = row_count_target;
    target->cols  = col_target;

    /* (Opcional, mas faz sentido para Klotski) – exigir mesma dimensão */
    if (initial->rows != target->rows || initial->cols != target->cols) {
        fprintf(stderr,
                "Erro: matrizes inicial e alvo têm dimensões diferentes "
                "(%dx%d vs %dx%d).\n",
                initial->rows, initial->cols,
                target->rows,  target->cols);
        return PARSE_ERR_INCONSISTENT_ROW;
    }

    return PARSE_OK;
}
