#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <ctype.h>

#define WIDTH  40
#define HEIGHT 20
#define MAX_LEN 800

int snakeX[MAX_LEN], snakeY[MAX_LEN];
int length, score, gameOver;
int foodX, foodY;
int dirX, dirY;

/* Move the console cursor (avoids screen flicker from system("cls")) */
void gotoxy(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hideCursor(void) {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

/* Put food at a random empty cell */
void placeFood(void) {
    int i, ok;
    do {
        ok = 1;
        foodX = rand() % (WIDTH - 2) + 1;
        foodY = rand() % (HEIGHT - 2) + 1;
        for (i = 0; i < length; i++) {
            if (snakeX[i] == foodX && snakeY[i] == foodY) {
                ok = 0;
                break;
            }
        }
    } while (!ok);
}

void setup(void) {
    length = 3;
    score = 0;
    gameOver = 0;
    dirX = 1;   /* start moving right */
    dirY = 0;

    /* snakeX[0], snakeY[0] is the head */
    snakeX[0] = WIDTH / 2;      snakeY[0] = HEIGHT / 2;
    snakeX[1] = WIDTH / 2 - 1;  snakeY[1] = HEIGHT / 2;
    snakeX[2] = WIDTH / 2 - 2;  snakeY[2] = HEIGHT / 2;

    placeFood();
}

void draw(void) {
    char screen[HEIGHT][WIDTH + 1];
    int x, y, i;

    /* Empty field with borders */
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1)
                screen[y][x] = '#';
            else
                screen[y][x] = ' ';
        }
        screen[y][WIDTH] = '\0';
    }

    screen[foodY][foodX] = '*';

    for (i = length - 1; i >= 1; i--)
        screen[snakeY[i]][snakeX[i]] = 'o';
    screen[snakeY[0]][snakeX[0]] = 'O';

    gotoxy(0, 0);
    for (y = 0; y < HEIGHT; y++)
        printf("%s\n", screen[y]);

    printf("Score: %d    (W/A/S/D = move, X = quit)\n", score);
}

void input(void) {
    if (_kbhit()) {
        int ch = tolower(_getch());
        switch (ch) {
            case 'w': if (dirY != 1)  { dirX = 0;  dirY = -1; } break;
            case 's': if (dirY != -1) { dirX = 0;  dirY = 1;  } break;
            case 'a': if (dirX != 1)  { dirX = -1; dirY = 0;  } break;
            case 'd': if (dirX != -1) { dirX = 1;  dirY = 0;  } break;
            case 'x': gameOver = 1; break;
        }
    }
}

void logic(void) {
    int i;
    int tailX = snakeX[length - 1];
    int tailY = snakeY[length - 1];

    /* Shift body forward */
    for (i = length - 1; i > 0; i--) {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    /* Move head */
    snakeX[0] += dirX;
    snakeY[0] += dirY;

    /* Hit wall */
    if (snakeX[0] <= 0 || snakeX[0] >= WIDTH - 1 ||
        snakeY[0] <= 0 || snakeY[0] >= HEIGHT - 1) {
        gameOver = 1;
        return;
    }

    /* Hit itself */
    for (i = 1; i < length; i++) {
        if (snakeX[i] == snakeX[0] && snakeY[i] == snakeY[0]) {
            gameOver = 1;
            return;
        }
    }

    /* Eat food */
    if (snakeX[0] == foodX && snakeY[0] == foodY) {
        if (length < MAX_LEN) {
            snakeX[length] = tailX;
            snakeY[length] = tailY;
            length++;
        }
        score += 10;
        placeFood();
    }
}

int main(void) {
    srand((unsigned int)time(NULL));
    hideCursor();
    system("cls");
    setup();

    while (!gameOver) {
        draw();
        input();
        logic();
        /* Console characters are taller than wide, so slow down vertical moves */
        Sleep(dirY != 0 ? 130 : 90);
    }

    gotoxy(0, HEIGHT + 2);
    printf("GAME OVER! Final score: %d\n", score);
    printf("Press any key to exit...");
    _getch();
    return 0;
}
