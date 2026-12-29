#include "first_bad_version.h"

int first_bad_version(int n, IsBadVersion is_bad_version) {
    int good = 0; /* the last version known to be good */
    for (int jump = 1 << 30; jump > 0; jump /= 2) {
        if (jump <= n - good && !is_bad_version(good + jump)) good += jump;
    }
    return good + 1;
}
