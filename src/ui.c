#include <ncurses.h>
#include "ui.h"

void init_ui() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    nodelay(stdscr, TRUE); 
    keypad(stdscr, TRUE);
    if (has_colors()) {
        start_color();
        use_default_colors();

        init_pair(1, COLOR_GREEN, -1);   // running
        init_pair(2, COLOR_YELLOW, -1);  // sleeping
        init_pair(3, COLOR_RED, -1);     //  / stopp
        init_pair(4, COLOR_CYAN, -1);    // head
    }
}

void end_ui() {
    endwin();
}

void draw_processes(Process processes[], int count, int selected, const char* status) {
    clear();

    // header
    
    
    mvprintw(0, 0, "%-6s %-20s %-5s %-10s %-10s",
        "PID", "NAME", "STATE", "VSZ", "RSS");

    short get_color(char state) {
        switch (state) {
        case 'R': return 1;
        case 'S': return 2;
        case 'D': return 2;
        case 'T': return 3;
        case 'Z': return 3;
        default: return 0;
        }
    }

    // for proces list
    for (int i = 0; i < count && i < LINES - 2; i++) {
        short color = get_color(processes[i].state);

        if (color) attron(COLOR_PAIR(color));
        if (i == selected) attron(A_REVERSE);

        mvprintw(i + 1, 0, "%-6d %-20s %-5c %-10ld %-10ld",
            processes[i].pid,
            processes[i].name,
            processes[i].state,
            processes[i].vsz,
            processes[i].rss);

        if (i == selected) attroff(A_REVERSE);
        if (color) attroff(COLOR_PAIR(color));
    }

    // status bar on last line
    attron(A_REVERSE);
    mvprintw(LINES - 1, 0, "%-80s", status ? status : "");
    attroff(A_REVERSE);

    refresh();
}