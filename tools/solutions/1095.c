//// h
/* Returns the number at an index of the hidden mountain array. */
typedef int (*Get)(int index);

/*
 * The numbers in a mountain array of this length rise strictly up to a peak and then fall strictly. Returns the smallest
 * index of the target, or -1, with few calls of get.
 */
int find_in_mountain_array(int target, Get get, int length);
//// v1
int find_in_mountain_array(int target, Get get, int length) {
    for (int i = 0; i < length; i++) {
        if (get(i) == target) return i;
    }
    return -1;
}
//// v2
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
//// test
static const int *numbers;

static int get(int index) { return numbers[index]; }

static int find(int target, const int *mountain, int n) {
    numbers = mountain;
    return find_in_mountain_array(target, get, n);
}

TEST(examples) {
    CHECK_INT(2, find(3, INTS(1, 2, 3, 4, 5, 3, 1)));
    CHECK_INT(-1, find(3, INTS(0, 1, 2, 4, 2, 1)));
    CHECK_INT(3, find(9, INTS(1, 3, 5, 9, 2)));
    CHECK_INT(4, find(2, INTS(1, 3, 5, 9, 2)));
    CHECK_INT(0, find(1, INTS(1, 5, 1)));
}
