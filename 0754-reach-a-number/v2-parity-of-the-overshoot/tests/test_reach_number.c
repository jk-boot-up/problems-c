#include "reach_number.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, reach_number(2));
    CHECK_INT(2, reach_number(3));
    CHECK_INT(1, reach_number(-1));
    CHECK_INT(5, reach_number(5));
    CHECK_INT(44723, reach_number(1000000000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
