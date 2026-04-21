#include <stdio.h>
#include <dirent.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdlib.h>
#include <dirent.h>

#include "process.h"

int get_processes(Process processes[], int max) {
    DIR* dir = opendir("/proc");
    struct dirent* entry;

    if (!dir) {
        perror("opendir");
        return 0;
    }

    int count = 0;

    while ((entry = readdir(dir)) != NULL && count < max) {
        int is_pid = 1;
        for (int i = 0; entry->d_name[i] != '\0'; i++) {
            if (!isdigit(entry->d_name[i])) {
                is_pid = 0;
                break;
            }
        }

        if (!is_pid) continue;

        int pid = atoi(entry->d_name);

        // ---- Read comm (name) ----
        char path[256];
        int written = snprintf(path, sizeof(path), "/proc/%s/comm", entry->d_name);

        if (written < 0 || written >= sizeof(path)) {
            continue; // path was truncated or error occurred
        }
        snprintf(path, sizeof(path), "/proc/%d/comm", pid);
        FILE* fp = fopen(path, "r");
        if (!fp) continue;

        char name[256];
        if (!fgets(name, sizeof(name), fp)) {
            fclose(fp);
            continue;
        }
        name[strcspn(name, "\n")] = '\0';
        fclose(fp);

        // ---- Read stat ----
        written = snprintf(path, sizeof(path), "/proc/%s/stat", entry->d_name);

        if (written < 0 || written >= sizeof(path)) {
            continue;
        }
        snprintf(path, sizeof(path), "/proc/%d/stat", pid);
        fp = fopen(path, "r");
        if (!fp) continue;

        char buffer[1024];
        if (!fgets(buffer, sizeof(buffer), fp)) {
            fclose(fp);
            continue;
        }
        fclose(fp);

        // Parse stat
        char state;
        long vsz, rss;


        char* ptr = buffer;

        
        strtok(ptr, " ");

        // Skip comm  i still dey touch am
        strtok(NULL, ")");

        ptr = strtok(NULL, " ");

        state = ptr[0];

    
        for (int i = 0; i < 20; i++) {
            ptr = strtok(NULL, " ");
            if (!ptr) break;
        }

        if (!ptr) continue;
        vsz = atol(ptr);

        ptr = strtok(NULL, " ");
        if (!ptr) continue;
        rss = atol(ptr);

       
        long page_size = sysconf(_SC_PAGESIZE) / 1024;
        rss *= page_size;

    
        processes[count].pid = pid;
        processes[count].state = state;
        processes[count].vsz = vsz;
        processes[count].rss = rss;

        strncpy(processes[count].name, name, sizeof(processes[count].name) - 1);
        processes[count].name[sizeof(processes[count].name) - 1] = '\0';

        count++;
    }

    closedir(dir);
    return count;
}
int compare_pid(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p1->pid - p2->pid;
}

int compare_rss(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p2->rss - p1->rss; // descending
}

int count_fds(int pid) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%d/fd", pid);

    DIR* dir = opendir(path);
    if (!dir) return -1;

    int count = 0;
    struct dirent* entry;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.')
            count++;
    }

    closedir(dir);
    return count;
}

int read_io_stats(int pid, long *read_bytes, long *write_bytes) {
    char path[256];
    int written = snprintf(path, sizeof(path), "/proc/%d/io", pid);
    if (written < 0 || written >= sizeof(path)) return -1;

    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    char line[256];
    *read_bytes = 0;
    *write_bytes = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "read_bytes: %ld", read_bytes) == 1) continue;
        if (sscanf(line, "write_bytes: %ld", write_bytes) == 1) continue;
    }

    fclose(fp);
    return 0;
}

int count_sockets(int pid) {
    char path[256];
    int written = snprintf(path, sizeof(path), "/proc/%d/fd", pid);
    if (written < 0 || written >= sizeof(path)) return -1;

    DIR *dir = opendir(path);
    if (!dir) return -1;

    int count = 0;
    struct dirent *entry;
    char linkpath[512];
    char target[512];

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') continue;

        snprintf(linkpath, sizeof(linkpath), "%s/%s", path, entry->d_name);

        ssize_t len = readlink(linkpath, target, sizeof(target) - 1);
        if (len != -1) {
            target[len] = '\0';
            if (strncmp(target, "socket:", 7) == 0) {
                count++;
            }
        }
    }

    closedir(dir);
    return count;
}

void sort_processes(Process processes[], int count, int mode) {
    if (mode == 0)
        qsort(processes, count, sizeof(Process), compare_pid);
    else
        qsort(processes, count, sizeof(Process), compare_rss);
}
void print_processes(Process processes[], int count) {
    printf("%-6s %-20s %-5s %-10s %-10s\n", "PID", "NAME", "STATE", "VSZ", "RSS");

    for (int i = 0; i < count; i++) {
        printf("%-6d %-20s %-5c %-10ld %-10ld\n",
            processes[i].pid,
            processes[i].name,
            processes[i].state,
            processes[i].vsz,
            processes[i].rss);
    }
}