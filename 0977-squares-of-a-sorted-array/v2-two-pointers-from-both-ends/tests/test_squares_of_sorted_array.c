#include "squares_of_sorted_array.h"
#include "test.h"

TEST(examples) {
    int out[5];
    sorted_squares(INTS(-4, -1, 0, 3, 10), out);
    CHECK_ARR(out, 5, 0, 1, 9, 16, 100);
    sorted_squares(INTS(-7, -3, 2, 3, 11), out);
    CHECK_ARR(out, 5, 4, 9, 9, 49, 121);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
