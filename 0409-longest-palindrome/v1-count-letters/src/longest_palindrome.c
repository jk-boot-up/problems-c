#include "longest_palindrome.h"

#include <stdbool.h>

int longest_palindrome(const char *s) {
    int count[128] = {0}, length = 0;
    bool odd = false;
    for (; *s; s++) count[(int)*s]++;
    for (int c = 0; c < 128; c++) {
        length += count[c] / 2 * 2;
        if (count[c] % 2 == 1) odd = true;
    }
    return length + odd; /* one single letter fits into the middle */
}
