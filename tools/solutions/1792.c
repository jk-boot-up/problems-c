//// h
/*
 * Each of the n classes is {students who will pass, all students}; the extra students, who all pass, are distributed.
 * Returns the largest possible average of the pass ratios.
 */
double max_average_ratio(int (*classes)[2], int n, int extra_students);
//// v1
typedef struct {
    double pass, total;
} Class;

/* Returns by how much one more student raises the ratio. */
static double gain(const Class *c) { return (c->pass + 1) / (c->total + 1) - c->pass / c->total; }

double max_average_ratio(int (*classes)[2], int n, int extra_students) {
    Class *now = xmalloc((size_t)n * sizeof *now);
    for (int i = 0; i < n; i++) now[i] = (Class){classes[i][0], classes[i][1]};
    while (extra_students-- > 0) {
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (gain(&now[i]) > gain(&now[best])) best = i;
        }
        now[best].pass++;
        now[best].total++;
    }
    double sum = 0;
    for (int i = 0; i < n; i++) sum += now[i].pass / now[i].total;
    free(now);
    return sum / n;
}
//// v2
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
//// test
TEST(examples) {
    CHECK_NEAR(0.78333, max_average_ratio(ROWS(2, {1, 2}, {3, 5}, {2, 2}), 2));
    CHECK_NEAR(0.53485, max_average_ratio(ROWS(2, {2, 4}, {3, 9}, {4, 5}, {2, 10}), 4));
    CHECK_NEAR(1.0, max_average_ratio(ROWS(2, {3, 3}), 5));
}
