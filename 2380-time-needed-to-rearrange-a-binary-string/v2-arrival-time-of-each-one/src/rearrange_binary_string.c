#include "rearrange_binary_string.h"

#include "util.h"

int seconds_to_remove_occurrences(const char *s) {
    int zeros = 0, time = 0;
    for (; *s; s++) {
        if (*s == '0') zeros++;
        else if (zeros > 0) time = imax(time + 1, zeros);
    }
    return time;
}
