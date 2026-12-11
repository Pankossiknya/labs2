#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <windows.h>

int **create_int_matrix(int rows, int cols) {
    int **matrix = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        matrix[i] = calloc(cols, sizeof(int));
    }
    return matrix;
}

char **create_char_matrix(int rows, int cols) {
    char **matrix = malloc(rows * sizeof(char *));
    for (int i = 0; i < rows; i++) {
        matrix[i] = malloc(cols * sizeof(char));
    }
    return matrix;
}

void free_int_matrix(int **matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void free_char_matrix(char **matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void init_view_field(char **view, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            view[i][j] = '.';
        }
    }
}

void print_board(char **view, int rows, int cols, int mines_count, int flags_count) {
    printf("\033[H\033[J"); 
    printf("   "); 
    for (int j = 0; j < cols; j++) {
        printf("%2d ", j);
    }
    printf("\n");
    for (int i = 0; i < rows; i++) {
        printf("%2d ", i);
        for (int j = 0; j < cols; j++) {
            printf(" %c ", view[i][j]);
        }
        printf("\n");
    }
    printf("\nМины: %d, Флаги: %d\n", mines_count, flags_count);
}

void place_mines(int **mines, int rows, int cols, int mines_count) {
    int placed = 0;
    while (placed < mines_count) {
        int r = rand() % rows;
        int c = rand() % cols;
        if (mines[r][c] == 0) {
            mines[r][c] = -1;
            placed++;
        }
    }
}

int count_adjacent_mines(int **mines, int rows, int cols, int r, int c) {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int nr = r + dr;
            int nc = c + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                if (mines[nr][nc] == -1) {
                    count++;
                }
            }
        }
    }
    return count;
}

void toggle_flag(char **view, int rows, int cols, int r, int c, int *flags_count) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) {
        return;
    }
    if (view[r][c] == '.') {
        view[r][c] = 'F';
        (*flags_count)++;
    } else if (view[r][c] == 'F') {
        view[r][c] = '.';
        (*flags_count)--;
    }
}

bool open_cell(int **mines, char **view, int rows, int cols, int r, int c, int *opened_safe_cells) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) {
        return true;
    }
    if (view[r][c] != '.') {
        return true;
    }
    if (mines[r][c] == -1) {
        return false;
    }
    int adj_mines = count_adjacent_mines(mines, rows, cols, r, c);
    view[r][c] = adj_mines + '0';
    (*opened_safe_cells)++;
    return true;
}

void reveal_all_mines(int **mines, char **view, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (mines[i][j] == -1) {
                view[i][j] = '*';
            }
        }
    }
}

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    srand(time(NULL));

    int rows, cols, mines_count;
    printf("Введи размер поля через пробел (например, 5 5): ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        printf("Ошибка: нужно ввести два числа через пробел!\n");
        return 1;
    }

    printf("Количество мин: ");
    if (scanf("%d", &mines_count) != 1) {
        printf("Ошибка: нужно ввести одно число!\n");
        return 1;
    }

    if (rows <= 0 || cols <= 0 || mines_count < 0 || mines_count >= rows * cols) {
        printf("Некорректный размер поля или количество мин\n");
        return 1;
    }

    int **mines = create_int_matrix(rows, cols);
    char **view = create_char_matrix(rows, cols);
    init_view_field(view, rows, cols);
    place_mines(mines, rows, cols, mines_count);

    int flags_count = 0;
    int opened_safe_cells = 0;
    int total_safe_cells = rows * cols - mines_count;

    while (1) {
        print_board(view, rows, cols, mines_count, flags_count);
        char cmd;
        int r, c;
        printf("Введи команду (o - открыть, f - флаг) и координаты через пробел (например, o 0 0): ");

        if (scanf(" %c %d %d", &cmd, &r, &c) != 3) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        if (cmd == 'f') {
            toggle_flag(view, rows, cols, r, c, &flags_count);
        } else if (cmd == 'o') {
            bool alive = open_cell(mines, view, rows, cols, r, c, &opened_safe_cells);

            if (!alive) {
                reveal_all_mines(mines, view, rows, cols);
                print_board(view, rows, cols, mines_count, flags_count);
                printf("Бум! Ты попал на мину и проиграл\n");
                break;
            }

            if (opened_safe_cells == total_safe_cells) {
                print_board(view, rows, cols, mines_count, flags_count);
                printf("Победа! Все безопасные клетки открыты\n");
                break;
            }
        }
    }

    free_int_matrix(mines, rows);
    free_char_matrix(view, rows);
    return 0;
}