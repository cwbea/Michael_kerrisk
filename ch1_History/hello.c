#include <ncurses.h>
#include <unistd.h>   // for usleep
#include <string.h>

int main() {
    initscr();              // start curses mode
    start_color();          // enable color functionality
    cbreak();               // disable line buffering
    noecho();               // don't echo pressed keys
    curs_set(0);            // hide the cursor

    // Initialize some color pairs (foreground, background)
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_CYAN, COLOR_BLACK);

    // Moving text demo
    char *msg = "Hello, ncurses with colors! Press any key to exit.";
    int len = strlen(msg);
    int row, col;
    getmaxyx(stdscr, row, col); // get terminal size

    for (int i = 0; i < col - len; i++) {
        clear();  // clear screen each frame

        // alternate colors based on i
        attron(COLOR_PAIR((i % 4) + 1));
        mvprintw(row/2, i, "%s", msg);
        attroff(COLOR_PAIR((i % 4) + 1));

        refresh();
        usleep(50000); // delay (50ms) for smooth animation

        if (getch() != ERR) break; // exit if a key is pressed
    }

    endwin();   // end curses mode
    return 0;
}

