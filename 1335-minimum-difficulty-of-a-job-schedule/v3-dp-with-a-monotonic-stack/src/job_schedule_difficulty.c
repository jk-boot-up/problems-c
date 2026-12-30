#include "job_schedule_difficulty.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_difficulty(const int *jobs, int n, int d) {
    if (n < d) return -1;
    size_t size = (size_t)n * sizeof(int);
    int *best = xmalloc(size), *next = xmalloc(size), *stack = xmalloc(size); /* best[j]: the jobs 0 to j */
    best[0] = jobs[0];
    for (int j = 1; j < n; j++) best[j] = imax(best[j - 1], jobs[j]);
    for (int day = 1; day < d; day++) {
        int top = 0;
        for (int j = day; j < n; j++) {
            next[j] = best[j - 1] + jobs[j]; /* job j alone on this day */
            while (top > 0 && jobs[stack[top - 1]] <= jobs[j]) { /* or together with easier ones */
                int i = stack[--top];
                next[j] = imin(next[j], next[i] - jobs[i] + jobs[j]);
            }
            if (top > 0) next[j] = imin(next[j], next[stack[top - 1]]); /* or with a harder one */
            stack[top++] = j;
        }
        int *t = best;
        best = next;
        next = t;
    }
    int result = best[n - 1];
    free(best);
    free(next);
    free(stack);
    return result;
}
