#include "min_increments_on_subarrays.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_number_operations(INTS(1, 2, 3, 2, 1)));
    CHECK_INT(4, min_number_operations(INTS(3, 1, 1, 2)));
    CHECK_INT(7, min_number_operations(INTS(3, 1, 5, 4, 2)));
    CHECK_INT(1, min_number_operations(INTS(1, 1, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
