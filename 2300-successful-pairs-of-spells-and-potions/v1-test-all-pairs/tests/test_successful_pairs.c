#include "successful_pairs.h"
#include "test.h"

TEST(examples) {
    int out[3];
    successful_pairs(INTS(5, 1, 3), INTS(1, 2, 3, 4, 5), 7, out);
    CHECK_ARR(out, 3, 4, 0, 3);
    successful_pairs(INTS(3, 1, 2), INTS(8, 5, 8), 16, out);
    CHECK_ARR(out, 3, 2, 0, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
