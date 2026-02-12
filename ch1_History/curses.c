#include <ncurses.h>

int main() {
    initscr();              // start curses mode
    printw("Hello, world"); // print text to the screen
    refresh();              // refresh screen to show it
    getch();                // wait for key press
    endwin();               // end curses mode
    return 0;
}
