#include <ncurses.h>
#include <stdlib.h>

#define MAX_SNAKE_LENGTH 100
#define DELAY 100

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

/* Move the snake in current direction */
void move_snake(Snake *snake)
{
    /* Shift body segments */
    for (int i = snake->length - 1; i > 0; i--) {
        snake->body[i] = snake->body[i - 1];
    }

    /* Move head based on direction */
    switch (snake->direction) {
        case UP:
            snake->body[0].y--;
            break;
        case DOWN:
            snake->body[0].y++;
            break;
        case LEFT:
            snake->body[0].x--;
            break;
        case RIGHT:
            snake->body[0].x++;
            break;
    }
}

/* Handle keyboard input */
void handle_input(Snake *snake, int key)
{
    switch (key) {
        case KEY_UP:
        case 'w':
        case 'k':
            if (snake->direction != DOWN)
                snake->direction = UP;
            break;
        case KEY_DOWN:
        case 's':
        case 'j':
            if (snake->direction != UP)
                snake->direction = DOWN;
            break;
        case KEY_LEFT:
        case 'a':
        case 'h':
            if (snake->direction != RIGHT)
                snake->direction = LEFT;
            break;
        case KEY_RIGHT:
        case 'd':
        case 'l':
            if (snake->direction != LEFT)
                snake->direction = RIGHT;
            break;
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
    int running = 1;
    int key;

    /* Initialize ncurses */
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(DELAY);

    /* Get terminal dimensions */
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    /* Initialize snake at center of screen */
    init_snake(&snake, max_y / 2, max_x / 2);

    /* Game loop */
    while (running) {
        /* Clear screen */
        clear();

        /* Draw border */
        box(stdscr, 0, 0);

        /* Display info */
        mvprintw(0, 2, " Snake - Press 'q' to quit ");

        /* Draw snake */
        draw_snake(&snake);

        refresh();

        /* Handle input */
        key = getch();
        if (key == 'q' || key == 'Q')
            running = 0;
        else
            handle_input(&snake, key);

        /* Move snake */
        move_snake(&snake);
    }

    /* Cleanup ncurses */
    endwin();

    return 0;
}
