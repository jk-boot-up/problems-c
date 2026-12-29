#include "valid_triangle_number.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, triangle_number(INTS(2, 2, 3, 4)));
    CHECK_INT(4, triangle_number(INTS(4, 2, 3, 4)));
    CHECK_INT(0, triangle_number(INTS(0, 0, 0)));
    CHECK_INT(0, triangle_number(INTS(1, 2, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
