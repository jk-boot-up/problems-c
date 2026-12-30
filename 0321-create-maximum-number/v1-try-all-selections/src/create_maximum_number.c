#include "create_maximum_number.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    const int *a, *b;
    int m, n, k;
    int *digits, *best;
} Search;

static bool larger(const int *x, const int *y, int k) {
    int i = 0;
    while (i < k && x[i] == y[i]) i++;
    return i < k && x[i] > y[i];
}

/* Chooses the next digit from a[i] or b[j] on. */
static void pick(Search *s, int i, int j, int size) {
    if (size == s->k) {
        if (larger(s->digits, s->best, s->k)) memcpy(s->best, s->digits, (size_t)s->k * sizeof(int));
        return;
    }
    int spare = s->m - i + s->n - j - (s->k - size), top = -1; /* so many digits may be skipped */
    for (int x = i; x < s->m && x - i <= spare; x++) top = imax(top, s->a[x]);
    for (int x = j; x < s->n && x - j <= spare; x++) top = imax(top, s->b[x]);
    s->digits[size] = top;
    for (int x = i; x < s->m && x - i <= spare; x++) {
        if (s->a[x] == top) pick(s, x + 1, j, size + 1);
    }
    for (int x = j; x < s->n && x - j <= spare; x++) {
        if (s->b[x] == top) pick(s, i, x + 1, size + 1);
    }
}

void max_number(const int *nums1, int m, const int *nums2, int n, int k, int *out) {
    Search s = {nums1, nums2, m, n, k, xmalloc((size_t)k * sizeof(int)), out};
    for (int i = 0; i < k; i++) out[i] = -1; /* smaller than every number */
    pick(&s, 0, 0, 0);
    free(s.digits);
}
