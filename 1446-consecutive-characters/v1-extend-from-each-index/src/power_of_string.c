#include "power_of_string.h"

#include "util.h"

int max_power(const char *s) {
    int best = 0;
    for (int i = 0; s[i]; i++) {
        int j = i;
        while (s[j] == s[i]) j++;
        best = imax(best, j - i);
    }
    return best;
}
