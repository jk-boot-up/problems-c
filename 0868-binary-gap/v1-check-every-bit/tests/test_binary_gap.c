#include "binary_gap.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, binary_gap(22));
    CHECK_INT(0, binary_gap(8));
    CHECK_INT(2, binary_gap(5));
    CHECK_INT(1, binary_gap(6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
