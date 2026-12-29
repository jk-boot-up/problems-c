#include "add_two_integers.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(17, sum(12, 5));
    CHECK_INT(-6, sum(-10, 4));
    CHECK_INT(0, sum(-7, 7));
    CHECK_INT(-200, sum(-100, -100));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
