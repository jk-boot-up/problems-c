#include "nice_subarrays.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, number_of_subarrays(INTS(1, 1, 2, 1, 1), 3));
    CHECK_INT(0, number_of_subarrays(INTS(2, 4, 6), 1));
    CHECK_INT(16, number_of_subarrays(INTS(2, 2, 2, 1, 2, 2, 1, 2, 2, 2), 2));
    CHECK_INT(3, number_of_subarrays(INTS(1, 3, 5), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
