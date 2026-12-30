#include "time_to_inform.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int num_of_minutes(int n, int head_id, const int *manager, const int *inform_time) {
    size_t size = (size_t)n * sizeof(int);
    int *first_child = xmalloc(size), *next_sibling = xmalloc(size), *time = xmalloc(size), *queue = xmalloc(size);
    for (int i = 0; i < n; i++) first_child[i] = -1;
    for (int i = 0; i < n; i++) {
        if (manager[i] == -1) continue;
        next_sibling[i] = first_child[manager[i]];
        first_child[manager[i]] = i;
    }
    int head = 0, tail = 0, best = 0;
    time[head_id] = 0;
    queue[tail++] = head_id;
    while (head < tail) {
        int p = queue[head++];
        best = imax(best, time[p]);
        for (int c = first_child[p]; c != -1; c = next_sibling[c]) {
            time[c] = time[p] + inform_time[p];
            queue[tail++] = c;
        }
    }
    free(first_child);
    free(next_sibling);
    free(time);
    free(queue);
    return best;
}
