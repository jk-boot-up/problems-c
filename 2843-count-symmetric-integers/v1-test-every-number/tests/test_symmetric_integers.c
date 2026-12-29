#include "symmetric_integers.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(9, count_symmetric_integers(1, 100));
    CHECK_INT(4, count_symmetric_integers(1200, 1230));
    CHECK_INT(624, count_symmetric_integers(1, 10000));
    CHECK_INT(493, count_symmetric_integers(56, 7788));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
