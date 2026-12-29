#include "find_in_mountain_array.h"

/* Searches the indices from lo to hi; the numbers rise for sign 1 and fall for -1. */
static int search(int target, Get get, int lo, int hi, int sign) {
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2, x = get(mid);
        if (x == target) return mid;
        if (sign * x < sign * target) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int find_in_mountain_array(int target, Get get, int length) {
    int lo = 0, hi = length - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (get(mid) < get(mid + 1)) lo = mid + 1; else hi = mid;
    }
    int left = search(target, get, 0, lo, 1);
    return left >= 0 ? left : search(target, get, lo, length - 1, -1);
}
