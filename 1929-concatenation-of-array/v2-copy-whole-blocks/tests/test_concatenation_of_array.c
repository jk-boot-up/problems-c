#include "concatenation_of_array.h"
#include "test.h"

TEST(examples) {
    int out[8];
    get_concatenation(INTS(1, 2, 1), out);
    CHECK_ARR(out, 6, 1, 2, 1, 1, 2, 1);
    get_concatenation(INTS(1, 3, 2, 1), out);
    CHECK_ARR(out, 8, 1, 3, 2, 1, 1, 3, 2, 1);
    get_concatenation(INTS(9), out);
    CHECK_ARR(out, 2, 9, 9);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
