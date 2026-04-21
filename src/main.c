#include <unistd.h>
#include <ncurses.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#include "process.h"
#include "ui.h"
#include "signals.h"




int main() {
    Process processes[MAX_PROCESSES];
    typedef enum {
        SORT_PID,
        SORT_RSS
    } SortMode;

    SortMode sort_mode = SORT_PID;
    
    int selected = 0;

    
    char status[256] = "Catch-Em. q: quit | up / down keys: nav | k: kill | s: stop | c: continue | m: sort RSS | p: sort PID | e: inspect";
    
    

    init_ui();

    while (1) {
       
        int count = get_processes(processes, MAX_PROCESSES);
        sort_processes(processes, count, sort_mode);
        if (count == 0) {
            snprintf(status, sizeof(status), "No processes found");
            draw_processes(processes, 0, 0, status);
            usleep(100000);
            continue;
        }

        if (selected >= count) selected = count - 1;
        if (selected < 0) selected = 0;

        draw_processes(processes, count, selected, status);

        int ch = getch();
        int pid = processes[selected].pid;

        switch (ch) {
        case KEY_UP:
            selected--;
            break;

        case KEY_DOWN:
            selected++;
            break;

        case 'k':
            if (pid == 1) {
                 snprintf(status, sizeof(status), "Refusing to act on PID 1");
                break;
            }
            if (kill_process(pid) == 0)
                snprintf(status, sizeof(status), "Killed PID %d", pid);
            else
                snprintf(status, sizeof(status), "Failed to kill PID %d", pid);
            break;

        case 'm':
            sort_mode = SORT_RSS;
            snprintf(status, sizeof(status), "Sorted by RSS (m) | PID (p)");
            break;

        case 'p':
            sort_mode = SORT_PID;
            snprintf(status, sizeof(status), "Sorted by PID");
            break;

        case 's':
            if (pid == 1) {
                snprintf(status, sizeof(status), "Refusing to act on PID 1");
                break;
            }
            if (stop_process(pid) == 0)
                snprintf(status, sizeof(status), "Stopped PID %d", pid);
            else
                snprintf(status, sizeof(status), "Failed to stop PID %d", pid);
            break;

        case 'c':
            if (pid == 1) {
                snprintf(status, sizeof(status), "Refusing to act on PID 1");
                break;
            }
            if (continue_process(pid) == 0)
                snprintf(status, sizeof(status), "Continued PID %d", pid);
            else
                snprintf(status, sizeof(status), "Failed to continue PID %d", pid);
            break;

        // case 'e': {
        //     int fds = count_fds(pid);

        //     clear();
        //     mvprintw(0, 0, "Inspecting PID %d", pid);
        //     mvprintw(2, 0, "Name: %s", processes[selected].name);
        //     mvprintw(3, 0, "State: %c", processes[selected].state);
        //     mvprintw(4, 0, "VSZ: %ld", processes[selected].vsz);
        //     mvprintw(5, 0, "RSS: %ld", processes[selected].rss);
        //     mvprintw(6, 0, "Open FDs: %d", fds);

        //     mvprintw(8, 0, "Press any key to return...");
        //     refresh();
        //     nodelay(stdscr, FALSE);
        //     getch();
        //     nodelay(stdscr, TRUE);
        //     break;
        // }

        case 'e': {
    int fds = count_fds(pid);

    long read_bytes = 0, write_bytes = 0;
    read_io_stats(pid, &read_bytes, &write_bytes);

    int sockets = count_sockets(pid);

    clear();

    mvprintw(0, 0, "Inspecting PID %d", pid);

    mvprintw(2, 0, "Name: %s", processes[selected].name);
    mvprintw(3, 0, "State: %c", processes[selected].state);
    mvprintw(4, 0, "VSZ: %ld", processes[selected].vsz);
    mvprintw(5, 0, "RSS: %ld", processes[selected].rss);

    mvprintw(7, 0, "Open FDs: %d", fds);

    mvprintw(9, 0, "I/O:");
    mvprintw(10, 2, "Read Bytes : %ld", read_bytes);
    mvprintw(11, 2, "Write Bytes: %ld", write_bytes);

    mvprintw(13, 0, "Network:");
    mvprintw(14, 2, "Open Sockets: %d", sockets);

    mvprintw(16, 0, "Press any key to return...");
    refresh();

    nodelay(stdscr, FALSE);
    getch();
    nodelay(stdscr, TRUE);
    break;
}

        case 'q':
            end_ui();
            return 0;
        }

        usleep(100000);
    }

    end_ui();
    return 0;
}