#ifndef UI_H
#define UI_H

#include "process.h"

void init_ui();
void end_ui();
void draw_processes(Process processes[], int count, int selected, const char* status);
#endif