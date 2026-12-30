/* Small helpers shared by the solutions: min / max, comparators for qsort, string copies. */
#ifndef UTIL_H
#define UTIL_H

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

static inline int imin(int a, int b) { return a < b ? a : b; }
static inline int imax(int a, int b) { return a > b ? a : b; }
static inline long long lmin(long long a, long long b) { return a < b ? a : b; }
static inline long long lmax(long long a, long long b) { return a > b ? a : b; }

static inline void swap_int(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

static inline int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static inline int cmp_ll(const void *a, const void *b) {
    long long x = *(const long long *)a, y = *(const long long *)b;
    return (x > y) - (x < y);
}

static inline int cmp_char(const void *a, const void *b) {
    return *(const unsigned char *)a - *(const unsigned char *)b;
}

/* Compares two elements of a char *[]. */
static inline int cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

/* Compares rows of an int[][k] (or structs starting with an int) by their first column. */
static inline int cmp_first(const void *a, const void *b) { return cmp_int(a, b); }

static inline void sort_ints(int *a, int n) {
    if (n > 1) qsort(a, (size_t)n, sizeof *a, cmp_int);
}

static inline int *copy_ints(const int *a, int n) {
    int *out = xmalloc((size_t)(n > 0 ? n : 1) * sizeof *out);
    if (n > 0) memcpy(out, a, (size_t)n * sizeof *out);
    return out;
}

static inline char *copy_mem(const char *s, int n) {
    char *out = xmalloc((size_t)n + 1);
    if (n > 0) memcpy(out, s, (size_t)n);
    out[n] = '\0';
    return out;
}

static inline char *copy_str(const char *s) { return copy_mem(s, (int)strlen(s)); }

#endif
