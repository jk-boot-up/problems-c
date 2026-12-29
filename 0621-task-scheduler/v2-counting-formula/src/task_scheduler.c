#include "task_scheduler.h"

#include <string.h>

#include "util.h"

int least_interval(const char *tasks, int n) {
    int count[26] = {0}, max_count = 0, tied = 0;
    for (const char *t = tasks; *t; t++) count[*t - 'A']++;
    for (int c = 0; c < 26; c++) {
        if (count[c] > max_count) {
            max_count = count[c];
            tied = 1;
        } else if (count[c] == max_count) {
            tied++;
        }
    }
    return imax((int)strlen(tasks), (max_count - 1) * (n + 1) + tied);
}
