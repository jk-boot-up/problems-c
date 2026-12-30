#include "loud_and_rich.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static int find(const Vec *above, const int *quiet, int *answer, int x) {
    if (answer[x] >= 0) return answer[x];
    answer[x] = x;
    for (int i = 0; i < above[x].len; i++) {
        int candidate = find(above, quiet, answer, above[x].data[i]);
        if (quiet[candidate] < quiet[answer[x]]) answer[x] = candidate;
    }
    return answer[x];
}

void loud_and_rich(int (*richer)[2], int count, const int *quiet, int n, int *answer) {
    Vec *above = xcalloc((size_t)n, sizeof *above);
    for (int i = 0; i < count; i++) vec_push(&above[richer[i][1]], richer[i][0]);
    for (int i = 0; i < n; i++) answer[i] = -1;
    for (int i = 0; i < n; i++) find(above, quiet, answer, i);
    for (int i = 0; i < n; i++) vec_free(&above[i]);
    free(above);
}
