//// h
/* Returns whether a version is bad. All versions after a bad one are bad, too. */
typedef bool (*IsBadVersion)(int version);

/* Returns the first bad one of the versions 1 to n; there is at least one. */
int first_bad_version(int n, IsBadVersion is_bad_version);
//// v1
int first_bad_version(int n, IsBadVersion is_bad_version) {
    int lo = 1, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (is_bad_version(mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// v2
int first_bad_version(int n, IsBadVersion is_bad_version) {
    int good = 0; /* the last version known to be good */
    for (int jump = 1 << 30; jump > 0; jump /= 2) {
        if (jump <= n - good && !is_bad_version(good + jump)) good += jump;
    }
    return good + 1;
}
//// sub
In this project the API is passed to the create function as an `IntPredicate`. => In this project the API is passed as a function pointer.
//// test
static int first_bad, calls;

static bool is_bad(int version) {
    calls++;
    return version >= first_bad;
}

static int solve(int n, int bad) {
    first_bad = bad;
    calls = 0;
    return first_bad_version(n, is_bad);
}

TEST(examples) {
    CHECK_INT(4, solve(5, 4));
    CHECK_INT(1, solve(1, 1));
    CHECK_INT(1, solve(10, 1));
    CHECK_INT(10, solve(10, 10));
}

TEST(huge_range_uses_few_calls) {
    CHECK_INT(1702766719, solve(2126753390, 1702766719));
    CHECK(calls <= 32);
    CHECK_INT(INT_MAX, solve(INT_MAX, INT_MAX));
}
