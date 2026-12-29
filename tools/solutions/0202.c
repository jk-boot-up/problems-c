//// h
/* Returns whether replacing n by the sum of its squared digits, again and again, ends at 1. */
bool is_happy(int n);
//// v1
static int next(int x) {
    int sum = 0;
    for (; x > 0; x /= 10) {
        int d = x % 10;
        sum += d * d;
    }
    return sum;
}

bool is_happy(int n) {
    HashMap seen = {0}; /* used as a set */
    while (n != 1 && map_add(&seen, n)) {
        n = next(n);
    }
    map_free(&seen);
    return n == 1;
}
//// v2
static int next(int x) {
    int sum = 0;
    for (; x > 0; x /= 10) {
        int d = x % 10;
        sum += d * d;
    }
    return sum;
}

bool is_happy(int n) {
    int slow = n, fast = next(n);
    while (fast != 1 && slow != fast) {
        slow = next(slow);
        fast = next(next(fast));
    }
    return fast == 1;
}
//// test
TEST(checks) {
    CHECK(is_happy(19));
    CHECK(!is_happy(2));
    CHECK(is_happy(1));
    CHECK(is_happy(7));
    CHECK(!is_happy(4));
}
