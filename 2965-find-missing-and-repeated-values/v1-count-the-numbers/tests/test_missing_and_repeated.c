#include "missing_and_repeated.h"
#include "test.h"

TEST(examples) {
    int out[2], a[][2] = {{1, 3}, {2, 2}}, b[][3] = {{9, 1, 7}, {8, 9, 2}, {3, 4, 6}}, c[][2] = {{1, 1}, {2, 3}};
    find_missing_and_repeated_values(2, a, out);
    CHECK_ARR(out, 2, 2, 4);
    find_missing_and_repeated_values(3, b, out);
    CHECK_ARR(out, 2, 9, 5);
    find_missing_and_repeated_values(2, c, out);
    CHECK_ARR(out, 2, 1, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
