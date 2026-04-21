#include <signal.h>
#include "signals.h"

int kill_process(int pid) {
    return kill(pid, SIGTERM);
}

int stop_process(int pid) {
    return kill(pid, SIGSTOP);
}

int continue_process(int pid) {
    return kill(pid, SIGCONT);
}