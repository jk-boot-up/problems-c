#include "infection_sequences.h"

#include <stdlib.h>

#include "alloc.h"

#define MOD 1000000007

int number_of_sequence(int n, const int *sick, int m) {
    long long *choose = xcalloc((size_t)n + 1, sizeof *choose), ways = 1; /* one row of Pascal's triangle */
    int row = 0;
    choose[0] = 1;
    for (int i = 0; i <= m; i++) {
        int from = i == 0 ? 0 : sick[i - 1] + 1, to = i == m ? n : sick[i], gap = to - from;
        for (int target = row + gap; row < target; row++) {
            for (int j = row + 1; j > 0; j--) choose[j] = (choose[j] + choose[j - 1]) % MOD;
        }
        ways = ways * choose[gap] % MOD; /* mix this gap into the order so far */
        if (i == 0 || i == m) continue;
        for (int k = 1; k < gap; k++) ways = ways * 2 % MOD; /* from the left or from the right */
    }
    free(choose);
    return (int)ways;
}
