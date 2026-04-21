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

// Fills the array and returns number of processes found
int get_processes(Process processes[], int max);
int count_fds(int pid);

// Debug print (temporary)
void sort_processes(Process processes[], int count, int mode);
void print_processes(Process processes[], int count);

#endif