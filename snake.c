#include <ncurses.h>
#include <stdlib.h>

#define MAX_SNAKE_LENGTH 100

/* Direction constants */
enum { UP, DOWN, LEFT, RIGHT };

/* Point structure for snake segments */
typedef struct {
    int y;
    int x;
} Point;

/* Snake structure */
typedef struct {
    Point body[MAX_SNAKE_LENGTH];
    int length;
    int direction;
} Snake;

/* Initialize snake at starting position */
void init_snake(Snake *snake, int start_y, int start_x)
{
    snake->length = 3;
    snake->direction = RIGHT;

    /* Create initial snake body */
    for (int i = 0; i < snake->length; i++) {
        snake->body[i].y = start_y;
        snake->body[i].x = start_x - i;
    }
}

/* Draw the snake on screen */
void draw_snake(const Snake *snake)
{
    /* Draw head */
    mvaddch(snake->body[0].y, snake->body[0].x, '@');

    /* Draw body */
    for (int i = 1; i < snake->length; i++) {
        mvaddch(snake->body[i].y, snake->body[i].x, 'o');
    }
}

int main(void)
{
    Snake snake;

    /* Initialize ncurses */
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    /* Get terminal dimensions */
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    /* Initialize snake at center of screen */
    init_snake(&snake, max_y / 2, max_x / 2);

    /* Draw border */
    box(stdscr, 0, 0);

    /* Draw snake */
    draw_snake(&snake);

    /* Display info */
    mvprintw(0, 2, " Snake Game - Press any key to exit ");
    refresh();

    /* Wait for key press */
    getch();

    /* Cleanup ncurses */
    endwin();

    return 0;
}
