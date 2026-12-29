#include "dominant_ones.h"

int number_of_substrings(const char *s) {
    int total = 0;
    for (int i = 0; s[i]; i++) {
        long long zeros = 0, ones = 0;
        for (int j = i; s[j]; j++) {
            if (s[j] == '0') zeros++; else ones++;
            total += ones >= zeros * zeros;
        }
    }
    return total;
}
