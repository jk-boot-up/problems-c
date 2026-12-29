#include "first_and_last_position.h"
#include "test.h"

TEST(present) {
    int out[2];
    search_range(INTS(5, 7, 7, 8, 8, 10), 8, out);
    CHECK_ARR(out, 2, 3, 4);
}

TEST(absent) {
    int out[2];
    search_range(INTS(5, 7, 7, 8, 8, 10), 6, out);
    CHECK_ARR(out, 2, -1, -1);
    search_range(NULL, 0, 0, out);
    CHECK_ARR(out, 2, -1, -1);
}

TEST(max_value) {
    int out[2];
    search_range(INTS(2147483647, 2147483647), 2147483647, out);
    CHECK_ARR(out, 2, 0, 1);
}

int main(void) {
    RUN(present);
    RUN(absent);
    RUN(max_value);
    return test_failures != 0;
}
