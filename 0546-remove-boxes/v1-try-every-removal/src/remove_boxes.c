#include "remove_boxes.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int remove_boxes(const int *boxes, int n) {
    int *rest = xmalloc((size_t)n * sizeof *rest), best = 0;
    for (int i = 0, j; i < n; i = j) {
        for (j = i; j < n && boxes[j] == boxes[i];) j++;
        for (int k = 0; k < i; k++) rest[k] = boxes[k];
        for (int k = j; k < n; k++) rest[i + k - j] = boxes[k];
        best = imax(best, (j - i) * (j - i) + remove_boxes(rest, n - (j - i)));
    }
    free(rest);
    return best;
}
