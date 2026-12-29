#include "smallest_letter_greater_than_target.h"

#include <string.h>

char next_greatest_letter(const char *letters, char target) {
    int n = (int)strlen(letters), lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (letters[mid] <= target) lo = mid + 1; else hi = mid;
    }
    return letters[lo % n];
}
