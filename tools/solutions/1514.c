//// h
/*
 * Edge i joins the nodes edges[i][0] and edges[i][1] and is passed successfully with probability prob[i]. Returns the
 * largest probability of a way from start to end, or 0 if there is none.
 */
double max_probability(int n, int (*edges)[2], int count, const double *prob, int start, int end);
//// v1
double max_probability(int n, int (*edges)[2], int count, const double *prob, int start, int end) {
    double *best = xcalloc((size_t)n, sizeof *best);
    best[start] = 1;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < count; i++) {
            double *a = &best[edges[i][0]], *b = &best[edges[i][1]];
            if (*a * prob[i] > *b) {
                *b = *a * prob[i];
                changed = true;
            }
            if (*b * prob[i] > *a) {
                *a = *b * prob[i];
                changed = true;
            }
        }
    }
    double result = best[end];
    free(best);
    return result;
}
//// v2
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
//// test
TEST(examples) {
    int e[][2] = {{0, 1}, {1, 2}, {0, 2}}, square[][2] = {{0, 1}, {1, 3}, {0, 2}, {2, 3}};
    CHECK_NEAR(0.25, max_probability(3, e, 3, (double[]){0.5, 0.5, 0.2}, 0, 2));
    CHECK_NEAR(0.3, max_probability(3, e, 3, (double[]){0.5, 0.5, 0.3}, 0, 2));
    CHECK_NEAR(0.0, max_probability(3, e, 1, (double[]){0.5}, 0, 2));
    CHECK_NEAR(0.72, max_probability(4, square, 4, (double[]){0.9, 0.8, 0.95, 0.7}, 0, 3));
}
