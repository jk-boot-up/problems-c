#include "average_pass_ratio.h"

#include <stdlib.h>

#include "alloc.h"

typedef struct {
    double gain, pass, total;
} Class; /* gain: by how much one more student raises the ratio */

static Class entry(double pass, double total) {
    return (Class){(pass + 1) / (total + 1) - pass / total, pass, total};
}

/* Moves the class at index i down until no child has a larger gain. */
static void sift_down(Class *heap, int n, int i) {
    Class moved = heap[i];
    for (int child; (child = 2 * i + 1) < n; i = child) {
        if (child + 1 < n && heap[child + 1].gain > heap[child].gain) child++;
        if (heap[child].gain <= moved.gain) break;
        heap[i] = heap[child];
    }
    heap[i] = moved;
}

double max_average_ratio(int (*classes)[2], int n, int extra_students) {
    Class *heap = xmalloc((size_t)n * sizeof *heap);
    for (int i = 0; i < n; i++) heap[i] = entry(classes[i][0], classes[i][1]);
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(heap, n, i);
    while (extra_students-- > 0) {
        heap[0] = entry(heap[0].pass + 1, heap[0].total + 1);
        sift_down(heap, n, 0);
    }
    double sum = 0;
    for (int i = 0; i < n; i++) sum += heap[i].pass / heap[i].total;
    free(heap);
    return sum / n;
}
