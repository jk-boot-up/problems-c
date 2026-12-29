#include "smallest_repunit.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, smallest_repunit_div_by_k(1));
    CHECK_INT(-1, smallest_repunit_div_by_k(2));
    CHECK_INT(3, smallest_repunit_div_by_k(3));
    CHECK_INT(6, smallest_repunit_div_by_k(7));
    CHECK_INT(-1, smallest_repunit_div_by_k(5));
    CHECK_INT(45, smallest_repunit_div_by_k(99999));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
