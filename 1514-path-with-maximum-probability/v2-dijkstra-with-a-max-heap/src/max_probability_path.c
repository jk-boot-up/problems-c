#include "max_probability_path.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

typedef struct {
    double probability;
    int node;
} Item;

/* The heap of the helper file has integer keys, so this one is written for double: the largest probability is on top. */
static void push(Item *heap, int size, Item item) {
    int i = size;
    for (; i > 0 && heap[(i - 1) / 2].probability < item.probability; i = (i - 1) / 2) heap[i] = heap[(i - 1) / 2];
    heap[i] = item;
}

/* Removes and returns the top of the size items. */
static Item pop(Item *heap, int size) {
    Item top = heap[0], last = heap[--size];
    int i = 0;
    for (int child = 1; child < size; child = 2 * i + 1) {
        if (child + 1 < size && heap[child + 1].probability > heap[child].probability) child++;
        if (heap[child].probability <= last.probability) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return top;
}

double max_probability(int n, int (*edges)[2], int count, const double *prob, int start, int end) {
    Vec *at = xcalloc((size_t)n, sizeof *at); /* the edges at each node */
    for (int i = 0; i < count; i++) {
        vec_push(&at[edges[i][0]], i);
        vec_push(&at[edges[i][1]], i);
    }
    double *best = xcalloc((size_t)n, sizeof *best), result = 0;
    Item *heap = xmalloc((size_t)(2 * count + 1) * sizeof *heap); /* each edge is used at most once per direction */
    int size = 0;
    best[start] = 1;
    push(heap, size++, (Item){1, start});
    while (size > 0) {
        Item top = pop(heap, size--);
        if (top.probability < best[top.node]) continue; /* a better way was found later */
        if (top.node == end) {
            result = top.probability;
            break;
        }
        for (int i = 0; i < at[top.node].len; i++) {
            int e = at[top.node].data[i], next = edges[e][0] == top.node ? edges[e][1] : edges[e][0];
            double p = top.probability * prob[e];
            if (p <= best[next]) continue;
            best[next] = p;
            push(heap, size++, (Item){p, next});
        }
    }
    for (int i = 0; i < n; i++) vec_free(&at[i]);
    free(at);
    free(best);
    free(heap);
    return result;
}
