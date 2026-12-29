#include "first_bad_version.h"

int first_bad_version(int n, IsBadVersion is_bad_version) {
    int lo = 1, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (is_bad_version(mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
