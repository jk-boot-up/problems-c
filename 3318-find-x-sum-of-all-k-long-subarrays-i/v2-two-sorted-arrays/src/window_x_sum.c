#include "window_x_sum.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "vec.h"

enum { BASE = 100 }; /* a pair is stored as BASE * count + value, so larger ones are more important */

typedef struct {
    Vec top, rest; /* sorted pairs */
    int count[51], sum, x;
} Window;

static int product(int pair) { return pair / BASE * (pair % BASE); }

/* Returns the index of the first pair that is not smaller. */
static int lower_bound(const Vec *pairs, int pair) {
    int lo = 0, hi = pairs->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (pairs->data[mid] >= pair) hi = mid; else lo = mid + 1;
    }
    return lo;
}

static void insert(Vec *pairs, int pair) {
    int at = lower_bound(pairs, pair);
    vec_push(pairs, pair);
    memmove(pairs->data + at + 1, pairs->data + at, (size_t)(pairs->len - 1 - at) * sizeof *pairs->data);
    pairs->data[at] = pair;
}

/* Removes the pair and returns whether it was there. */
static bool erase(Vec *pairs, int pair) {
    int at = lower_bound(pairs, pair);
    if (at == pairs->len || pairs->data[at] != pair) return false;
    pairs->len--;
    memmove(pairs->data + at, pairs->data + at + 1, (size_t)(pairs->len - at) * sizeof *pairs->data);
    return true;
}

/* Moves the best pair of the rest to the top. */
static void raise_best(Window *w) {
    int best = vec_pop(&w->rest);
    w->sum += product(best);
    insert(&w->top, best);
}

static void change(Window *w, int value, int by) {
    int old = BASE * w->count[value] + value;
    if (erase(&w->top, old)) w->sum -= product(old);
    else erase(&w->rest, old);
    w->count[value] += by;
    if (w->count[value] > 0) insert(&w->rest, BASE * w->count[value] + value);
    if (w->top.len < w->x && w->rest.len > 0) raise_best(w);
    if (w->rest.len > 0 && vec_top(&w->rest) > w->top.data[0]) {
        int weakest = w->top.data[0];
        erase(&w->top, weakest);
        w->sum -= product(weakest);
        raise_best(w);
        insert(&w->rest, weakest);
    }
}

void find_x_sum(const int *nums, int n, int k, int x, int *out) {
    Window w = {.x = x};
    for (int i = 0; i < n; i++) {
        change(&w, nums[i], 1);
        if (i >= k) change(&w, nums[i - k], -1);
        if (i >= k - 1) out[i - k + 1] = w.sum;
    }
    vec_free(&w.top);
    vec_free(&w.rest);
}
