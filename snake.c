#include <ncurses.h>
#include <stdlib.h>

int main(void)
{
    /* Initialize ncurses */
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    /* Get terminal dimensions */
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    /* Draw border */
    box(stdscr, 0, 0);

    /* Display welcome message */
    mvprintw(max_y / 2, (max_x - 24) / 2, "Snake Game - Press any key");
    refresh();

    /* Wait for key press */
    getch();

    /* Cleanup ncurses */
    endwin();

    return 0;
}
