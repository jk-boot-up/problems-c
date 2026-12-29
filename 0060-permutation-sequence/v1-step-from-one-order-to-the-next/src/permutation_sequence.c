#include "permutation_sequence.h"

#include "util.h"

static void swap(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
}

static void next(char *a, int n) {
    int i = n - 2, j = n - 1;
    while (a[i] > a[i + 1]) i--;
    while (a[j] < a[i]) j--;
    swap(&a[i], &a[j]);
    for (int l = i + 1, r = n - 1; l < r; l++, r--) swap(&a[l], &a[r]);
}

char *get_permutation(int n, int k) {
    char *digits = copy_mem("123456789", n);
    for (int step = 1; step < k; step++) next(digits, n);
    return digits;
}
