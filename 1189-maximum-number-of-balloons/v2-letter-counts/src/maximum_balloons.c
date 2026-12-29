#include "maximum_balloons.h"

#include "util.h"

int max_number_of_balloons(const char *text) {
    int c[26] = {0};
    for (; *text; text++) c[*text - 'a']++;
    int once = imin(c['b' - 'a'], imin(c['a' - 'a'], c['n' - 'a']));
    int twice = imin(c['l' - 'a'], c['o' - 'a']);
    return imin(once, twice / 2);
}
