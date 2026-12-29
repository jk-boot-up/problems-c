#include "height_checker.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, height_checker(INTS(1, 1, 4, 2, 1, 3)));
    CHECK_INT(5, height_checker(INTS(5, 1, 2, 3, 4)));
    CHECK_INT(0, height_checker(INTS(1, 2, 3, 4, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
