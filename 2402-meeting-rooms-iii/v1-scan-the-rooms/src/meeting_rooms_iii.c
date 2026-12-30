#include "meeting_rooms_iii.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int most_booked(int n, int (*meetings)[2], int m) {
    int (*sorted)[2] = xmalloc((size_t)m * sizeof *sorted), *count = xcalloc((size_t)n, sizeof *count), best = 0;
    long long *free_at = xcalloc((size_t)n, sizeof *free_at);
    memcpy(sorted, meetings, (size_t)m * sizeof *sorted);
    qsort(sorted, (size_t)m, sizeof *sorted, cmp_first);
    for (int i = 0; i < m; i++) {
        int start = sorted[i][0], room = 0;
        for (int r = 0; r < n; r++) {
            if (free_at[r] <= start) {
                room = r;
                break;
            }
            if (free_at[r] < free_at[room]) room = r;
        }
        free_at[room] = lmax(free_at[room], start) + sorted[i][1] - start;
        count[room]++;
    }
    for (int r = 1; r < n; r++) {
        if (count[r] > count[best]) best = r;
    }
    free(sorted);
    free(count);
    free(free_at);
    return best;
}
