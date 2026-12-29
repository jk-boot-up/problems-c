#include "beautiful_arrangement.h"

#include "util.h"

/* Returns the ways to put the numbers a[1] to a[position] on the first places. */
static int fill(int *a, int position) {
    if (position < 2) return 1;
    int ways = 0;
    for (int i = 1; i <= position; i++) {
        if (a[i] % position != 0 && position % a[i] != 0) continue;
        swap_int(&a[i], &a[position]);
        ways += fill(a, position - 1);
        swap_int(&a[i], &a[position]);
    }
    return ways;
}

int count_arrangement(int n) {
    int numbers[16];
    for (int i = 0; i <= n; i++) numbers[i] = i;
    return fill(numbers, n);
}
