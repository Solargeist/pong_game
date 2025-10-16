#include <ncurses.h>
#include <stdio.h>

// отрисовка игрового поля и ракеток
void draw_field(int h, int w, int ball_x, int ball_y, int lr, int rr, int s1, int s2) {
    clear();
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (y == 0 || y == h - 1)
                printw("#");                // верхняя и нижняя границы
            else if (x == 0 || x == w - 1)  // левая и правая границы
                printw("#");

            else if (x == w / 2)  // центральная линия
                printw(".");

            else if (x == 2 && y >= lr && y < lr + 3)  // ракетки
                printw("|");
            else if (x == w - 3 && y >= rr && y < rr + 3)
                printw("|");

            else if (x == ball_x && y == ball_y)  // мяч
                printw("O");

            else if (y == 3 && x == w / 4) {  // выводим счет
                printw("%d", s1);
            } else if (y == 3 && x == w - w / 4) {
                printw("%d", s2);
            } else
                printw(" ");  // пустое поле
        }
        printw("\n");
    }
    return;
}

// столкнулся ли мячик с левой ракеткой
int with_left(int ball_x, int ball_y, int ball_dx, int lr) {
    int res;
    if (ball_x == 4 && ball_dx == -1 && ball_y >= lr && ball_y < lr + 3) {
        res = 1;
    } else {
        res = 0;
    }
    return res;
}

// столкнулся ли мячик с правой ракеткой
int with_right(int ball_x, int ball_y, int ball_dx, int rr, int w) {
    int res = 0;
    if (ball_x == w - 4 && ball_dx == 1) {
        if (ball_y >= rr && ball_y < rr + 3) {
            res = 1;
        }
    } else {
        res = 0;
    }
    return res;
}

void play(int h, int w, int ball_x, int ball_y, int ball_dx, int ball_dy, int lr, int rr, int s1, int s2) {
    while (1) {
        draw_field(h, w, ball_x, ball_y, lr, rr, s1, s2);
        char round = getch();
        if (round == 'q')  // обработка ввода
            break;
        else if (round == 'a' && lr > 1) {
            lr--;
        } else if (round == 'z' && lr < h - 4) {
            lr++;
        } else if (round == 'k' && rr > 1) {
            rr--;
        } else if (round == 'm' && rr < h - 4) {
            rr++;
        }
        if (with_left(ball_x, ball_y, ball_dx, lr)) {  // с л. ракеткой
            ball_dx *= -1;
        } else if (with_right(ball_x, ball_y, ball_dx, rr, w)) {  // с п. ракеткой
            ball_dx *= -1;
        } else if (ball_y <= 1 || ball_y >= h - 2) {  // с верхом низом
            ball_dy *= -1;
        }
        if (ball_x <= 2 && !(ball_y >= lr && ball_y < lr + 3)) {  // с л. границей
            s2++;
            ball_x = w / 2;
            ball_y = h / 2;
            ball_dx = 1;
        } else if (ball_x >= w - 2) {  // с п. границей
            s1++;
            ball_x = w / 2;
            ball_y = h / 2;
            ball_dx = -1;
        }
        ball_x += ball_dx;
        ball_y += ball_dy;
        if (s1 == 21 || s2 == 21) {
            break;
        }
        napms(100);
    }
}

int main() {
    int h = 25, w = 80;
    int ball_x = w / 2, ball_y = h / 2;
    int ball_dx = 1, ball_dy = -1;
    int s1 = 0, s2 = 0;
    int lr = h / 2 - 1, rr = h / 2 - 1;

    initscr();
    noecho();
    cbreak();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    play(h, w, ball_x, ball_y, ball_dx, ball_dy, lr, rr, s1, s2);
    endwin();
    return 0;
}
