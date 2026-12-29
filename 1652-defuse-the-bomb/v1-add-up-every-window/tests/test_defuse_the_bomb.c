#include "defuse_the_bomb.h"
#include "test.h"

TEST(examples) {
    int out[4];
    decrypt(INTS(5, 7, 1, 4), 3, out);
    CHECK_ARR(out, 4, 12, 10, 16, 13);
    decrypt(INTS(1, 2, 3, 4), 0, out);
    CHECK_ARR(out, 4, 0, 0, 0, 0);
    decrypt(INTS(2, 4, 9, 3), -2, out);
    CHECK_ARR(out, 4, 12, 5, 6, 13);
    decrypt(INTS(7), 0, out);
    CHECK_ARR(out, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
