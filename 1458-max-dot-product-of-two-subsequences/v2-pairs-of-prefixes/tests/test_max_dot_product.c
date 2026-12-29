#include "max_dot_product.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(18, max_dot_product(INTS(2, 1, -2, 5), INTS(3, 0, -6)));
    CHECK_INT(21, max_dot_product(INTS(3, -2), INTS(2, -6, 7)));
    CHECK_INT(-1, max_dot_product(INTS(-1, -1), INTS(1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
