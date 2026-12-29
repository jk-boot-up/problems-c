#include "count_square_triples.h"

#include <math.h>

int count_triples(int n) {
    int count = 0;
    for (int a = 1; a <= n; a++) {
        for (int b = a + 1; a * a + b * b <= n * n; b++) {
            int c = (int)lround(sqrt(a * a + b * b));
            if (c * c == a * a + b * b) count += 2;
        }
    }
    return count;
}
