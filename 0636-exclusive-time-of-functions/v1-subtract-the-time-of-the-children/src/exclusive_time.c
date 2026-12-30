#include "exclusive_time.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef struct {
    int id, start;
} Call;

void exclusive_time(int n, char *const *logs, int count, int *time) {
    Call *calls = xmalloc((size_t)count * sizeof *calls);
    int size = 0;
    memset(time, 0, (size_t)n * sizeof *time);
    for (int i = 0; i < count; i++) {
        int id, t;
        char event[6];
        sscanf(logs[i], "%d:%5[a-z]:%d", &id, event, &t);
        if (strcmp(event, "start") == 0) {
            calls[size++] = (Call){id, t};
            continue;
        }
        int duration = t - calls[--size].start + 1;
        time[id] += duration;
        if (size > 0) time[calls[size - 1].id] -= duration;
    }
    free(calls);
}
