#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCESSES 1024

typedef struct {
    int pid;
    char name[256];
    char state;
    long vsz;
    long rss;
} Process;

// the array that returns number of processes found and i/o, socket stuff
int get_processes(Process processes[], int max);
int count_fds(int pid);

int read_io_stats(int pid, long *read_bytes, long *write_bytes);

int count_sockets(int pid);
// for temp debug
void sort_processes(Process processes[], int count, int mode);
void print_processes(Process processes[], int count);

#endif