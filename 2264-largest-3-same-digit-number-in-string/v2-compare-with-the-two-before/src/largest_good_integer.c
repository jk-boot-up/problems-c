#include "largest_good_integer.h"

#include "util.h"

const char *largest_good_integer(const char *num) {
    static const char *const GOOD[] = {"000", "111", "222", "333", "444", "555", "666", "777", "888", "999"};
    int best = -1;
    for (int i = 2; num[0] && num[1] && num[i]; i++) {
        if (num[i] == num[i - 1] && num[i] == num[i - 2]) best = imax(best, num[i] - '0');
    }
    return best < 0 ? "" : GOOD[best];
}
