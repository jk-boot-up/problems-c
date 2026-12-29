#include "bounded_array_maximum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_value(4, 2, 6));
    CHECK_INT(3, max_value(6, 1, 10));
    CHECK_INT(24, max_value(1, 0, 24));
    CHECK_INT(7, max_value(3, 2, 18));
    CHECK_INT(1, max_value(5, 0, 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
