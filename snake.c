#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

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

/* Game state */
typedef struct {
    Point food;
    int max_y;
    int max_x;
    int score;
    int game_over;
} Game;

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

/* Initialize game state */
void init_game(Game *game)
{
    game->score = 0;
    game->game_over = 0;
}

/* Spawn food at random location */
void spawn_food(Game *game, const Snake *snake)
{
    int valid;
    do {
        valid = 1;
        game->food.y = (rand() % (game->max_y - 2)) + 1;
        game->food.x = (rand() % (game->max_x - 2)) + 1;

        /* Make sure food doesn't spawn on snake */
        for (int i = 0; i < snake->length; i++) {
            if (game->food.y == snake->body[i].y &&
                game->food.x == snake->body[i].x) {
                valid = 0;
                break;
            }
        }
    } while (!valid);
}

/* Check if snake collides with walls */
int check_wall_collision(const Snake *snake, const Game *game)
{
    int head_y = snake->body[0].y;
    int head_x = snake->body[0].x;

    return (head_y <= 0 || head_y >= game->max_y - 1 ||
            head_x <= 0 || head_x >= game->max_x - 1);
}

/* Check if snake collides with itself */
int check_self_collision(const Snake *snake)
{
    for (int i = 1; i < snake->length; i++) {
        if (snake->body[0].y == snake->body[i].y &&
            snake->body[0].x == snake->body[i].x) {
            return 1;
        }
    }
    return 0;
}

/* Check if snake eats food */
int check_food_collision(const Snake *snake, const Game *game)
{
    return (snake->body[0].y == game->food.y &&
            snake->body[0].x == game->food.x);
}

/* Grow the snake by one segment */
void grow_snake(Snake *snake)
{
    if (snake->length < MAX_SNAKE_LENGTH) {
        /* Add segment at tail position */
        snake->body[snake->length] = snake->body[snake->length - 1];
        snake->length++;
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

/* Draw food on screen */
void draw_food(const Game *game)
{
    mvaddch(game->food.y, game->food.x, '*');
}

/* Display game over screen */
void show_game_over(const Game *game)
{
    int center_y = game->max_y / 2;
    int center_x = game->max_x / 2;

    mvprintw(center_y - 2, center_x - 5, "GAME OVER");
    mvprintw(center_y, center_x - 8, "Final Score: %d", game->score);
    mvprintw(center_y + 2, center_x - 12, "Press 'r' to restart");
    mvprintw(center_y + 3, center_x - 10, "Press 'q' to quit");
}

int main(void)
{
    Snake snake;
    Game game;
    int running = 1;
    int key;

    /* Seed random number generator */
    srand(time(NULL));

    /* Initialize ncurses */
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(DELAY);

    /* Get terminal dimensions */
    getmaxyx(stdscr, game.max_y, game.max_x);

    /* Initialize game and snake */
    init_game(&game);
    init_snake(&snake, game.max_y / 2, game.max_x / 2);

    /* Spawn initial food */
    spawn_food(&game, &snake);

    /* Game loop */
    while (running) {
        /* Clear screen */
        clear();

        /* Draw border */
        box(stdscr, 0, 0);

        if (game.game_over) {
            /* Show game over screen */
            show_game_over(&game);
            refresh();

            /* Handle game over input */
            key = getch();
            if (key == 'q' || key == 'Q') {
                running = 0;
            } else if (key == 'r' || key == 'R') {
                /* Restart game */
                init_game(&game);
                init_snake(&snake, game.max_y / 2, game.max_x / 2);
                spawn_food(&game, &snake);
            }
            continue;
        }

        /* Display score */
        mvprintw(0, 2, " Snake | Score: %d | 'q' to quit ", game.score);

        /* Draw food */
        draw_food(&game);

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

        /* Check food collision */
        if (check_food_collision(&snake, &game)) {
            grow_snake(&snake);
            game.score += 10;
            spawn_food(&game, &snake);
        }

        /* Check wall collision */
        if (check_wall_collision(&snake, &game))
            game.game_over = 1;

        /* Check self collision */
        if (check_self_collision(&snake))
            game.game_over = 1;
    }

    /* Cleanup ncurses */
    endwin();

    return 0;
}
