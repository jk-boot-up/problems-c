#include "koko_eating_bananas.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, min_eating_speed(INTS(3, 6, 7, 11), 8));
    CHECK_INT(30, min_eating_speed(INTS(30, 11, 23, 4, 20), 5));
    CHECK_INT(23, min_eating_speed(INTS(30, 11, 23, 4, 20), 6));
}

TEST(huge) {
    CHECK_INT(2, min_eating_speed(INTS(1000000000, 1000000000), 1000000000));
}

int main(void) {
    RUN(examples);
    RUN(huge);
    return test_failures != 0;
}
