#include "next_greater_element_iii.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static void swap_char(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
}

int next_greater_element(int n) {
    char d[12];
    int length = snprintf(d, sizeof d, "%d", n), i = length - 2, j = length - 1;
    while (i >= 0 && d[i] >= d[i + 1]) i--;
    if (i < 0) return -1;
    while (d[j] <= d[i]) j--;
    swap_char(&d[i], &d[j]);
    for (int l = i + 1, r = length - 1; l < r; l++, r--) swap_char(&d[l], &d[r]);
    long long value = strtoll(d, NULL, 10);
    return value > INT_MAX ? -1 : (int)value;
}
