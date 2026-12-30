#include "exclusive_time.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void exclusive_time(int n, char *const *logs, int count, int *time) {
    int *stack = xmalloc((size_t)count * sizeof *stack), size = 0, from = 0;
    memset(time, 0, (size_t)n * sizeof *time);
    for (int i = 0; i < count; i++) {
        int id, t;
        char event[6];
        sscanf(logs[i], "%d:%5[a-z]:%d", &id, event, &t);
        if (strcmp(event, "start") == 0) {
            if (size > 0) time[stack[size - 1]] += t - from;
            stack[size++] = id;
            from = t;
        } else {
            time[stack[--size]] += t - from + 1;
            from = t + 1;
        }
    }
    free(stack);
}
