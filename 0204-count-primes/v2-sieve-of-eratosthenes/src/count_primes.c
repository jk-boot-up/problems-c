#include "count_primes.h"

#include <stdbool.h>
#include <stdlib.h>

int count_primes(int n) {
    bool *composite = calloc((size_t)n + 1, sizeof *composite);
    int count = 0;
    for (int i = 2; i < n; i++) {
        if (composite[i]) continue;
        count++;
        for (long long j = (long long)i * i; j < n; j += i) composite[j] = true;
    }
    free(composite);
    return count;
}
