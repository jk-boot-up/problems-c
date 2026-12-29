#include "maximum_gain.h"

#include "util.h"

int maximum_gain(const char *s, int x, int y) {
    char first = x >= y ? 'a' : 'b', second = x >= y ? 'b' : 'a'; /* the pair with more points */
    int high = imax(x, y), low = imin(x, y), open = 0, rest = 0, gain = 0;
    for (; *s; s++) {
        if (*s == first) {
            open++;
        } else if (*s != second) {
            gain += low * imin(open, rest);
            open = rest = 0;
        } else if (open > 0) {
            open--;
            gain += high;
        } else {
            rest++;
        }
    }
    return gain + low * imin(open, rest);
}
