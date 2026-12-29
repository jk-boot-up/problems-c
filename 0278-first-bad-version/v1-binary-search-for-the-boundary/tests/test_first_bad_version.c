#include "first_bad_version.h"
#include "test.h"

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

int main(void) {
    RUN(examples);
    RUN(huge_range_uses_few_calls);
    return test_failures != 0;
}
