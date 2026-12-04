#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

static struct termios orig_termios;

void disable_raw_mode(void) { //ВЫЙти 
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

void enable_raw_mode(void) { //ВКЛЮЧИТЬ РЕЖИМ ДЛЯ ЗМЕЙКИ
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

int klavish(void) { //НАЖАТИЕ КЛАВИШ ПРОВЕРКА
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int is_snake(const int *snake, int length, int cell) { //КЛЕТКА = ЗМЕЯ
    for (int i = 0; i < length; i++) {
        if (snake[i] == cell) return 1;
    }
    return 0;
}

int spawnfood(int rows, int cols, const int *snake, int length) { //ЕДА
    int cell;
    do {
        int x = rand() % cols;
        int y = rand() % rows;
        cell = y * cols + x;
    } while (is_snake(snake, length, cell));
    return cell;
}

void drawframes(char *field, int rows, int cols, const int *snake, int length, int food, int score) { //КАДРЫ
    
    printf("\033[H\033[2J");

    for (int i = 0; i < rows * cols; i++) {
        field[i] = ' ';
    }

    field[food] = '*';
    for (int i = 0; i < length - 1; i++) {
        field[snake[i]] = 'o';
    }
    field[snake[length - 1]] = '#';

    putchar('+');
    for (int x = 0; x < cols; x++) putchar('-');
    puts("+");

    for (int y = 0; y < rows; y++) {
        putchar('|');
        for (int x = 0; x < cols; x++) {
            putchar(field[y * cols + x]);
        }
        puts("|");
    }

    putchar('+');
    for (int x = 0; x < cols; x++) putchar('-');
    puts("+");
    printf("Счет: %d | Длина: %d | Управление: W A S D (SPACE - выход)\n", score, length);
    fflush(stdout);
}

int main(void) { //SТАРТ
    int rows = 10; 
    int cols = 20; 

    printf("Введите размеры поля N M (10 20 default): ");
    if (scanf("%d %d", &rows, &cols) != 2 || rows < 5 || cols < 8) {
        rows = 10;
        cols = 20;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    srand((unsigned int)time(NULL));

    char *field = (char *)malloc((size_t)(rows * cols) * sizeof(char));
    if (!field) return 1;

    int length = 4;
    int *snake = (int *)malloc((size_t)length * sizeof(int));
    if (!snake) {
        free(field);
        return 1;
    }
//СТАРТ ПОЛОЖЕНИЕ
    int start_y = rows / 2;
    int start_x = cols / 2 - 2;
    for (int i = 0; i < length; i++) {
        snake[i] = start_y * cols + (start_x + i);
    }

    int food = spawnfood(rows, cols, snake, length);
    int dx = 1, dy = 0;
    int score = 0;
    useconds_t delay_us = 250000; 
    int game_over = 0;

    enable_raw_mode();

    while (!game_over) { //УПРАВЛЕНИЕ
        drawframes(field, rows, cols, snake, length, food, score);
        usleep(delay_us); //Задержка анимациии

        char key = 0;
        while (klavish()) {
            key = (char)getchar();
        }

        if ((key == 'w' || key == 'W') && dy != 1) { dx = 0; dy = -1; }
        else if ((key == 's' || key == 'S') && dy != -1) { dx = 0; dy = 1; }
        else if ((key == 'a' || key == 'A') && dx != 1) { dx = -1; dy = 0; }
        else if ((key == 'd' || key == 'D') && dx != -1) { dx = 1; dy = 0; }
        else if (key == ' ') break;

        int head_cell = snake[length - 1];
        int head_x = (head_cell % cols) + dx;
        int head_y = (head_cell / cols) + dy;

        if (head_x < 0 || head_x >= cols || head_y < 0 || head_y >= rows) { //GAEMOVER
            game_over = 1;
            break;
        }

        int new_head = head_y * cols + head_x;
        int ate_food = (new_head == food);
        int start_idx = ate_food ? 0 : 1; 
        for (int i = start_idx; i < length; i++) {
            if (snake[i] == new_head) {
                game_over = 1;
                break;
            }
        }
        if (game_over) break;

        if (ate_food) {
            int *tmp = (int *)realloc(snake, (size_t)(length + 1) * sizeof(int));
            if (!tmp) break;
            snake = tmp;
            snake[length] = new_head;
            length++;

            score += 10;
            if (delay_us > 60000) {
                delay_us -= 15000;
            }

            if (length == rows * cols) {
                drawframes(field, rows, cols, snake, length, food, score);
                puts("Победа! Все поле заполнено!");
                break;
            }
            
            food = spawnfood(rows, cols, snake, length);
        } else {
            for (int i = 0; i < length - 1; i++) {
                snake[i] = snake[i + 1];
            }
            snake[length - 1] = new_head;
        }
    }

    if (game_over) {
        puts("Игра окончена! Столкновение со стеной или с собой.");
        printf("Итоговый счет: %d\n", score);
    }

    free(snake);
    free(field);
    return 0;
}