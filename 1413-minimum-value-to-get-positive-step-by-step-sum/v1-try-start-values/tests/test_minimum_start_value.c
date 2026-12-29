#include "minimum_start_value.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, min_start_value(INTS(-3, 2, -3, 4, 2)));
    CHECK_INT(1, min_start_value(INTS(1, 2)));
    CHECK_INT(5, min_start_value(INTS(1, -2, -3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
