#include "lexicographical_numbers.h"

void lexical_order(int n, int *out) {
    int cur = 1;
    for (int i = 0; i < n; i++) {
        out[i] = cur;
        if (cur * 10 <= n) {
            cur *= 10;
        } else {
            while (cur % 10 == 9 || cur + 1 > n) cur /= 10;
            cur++;
        }
    }
}
