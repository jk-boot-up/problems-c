#include "subarrays_divisible_by_k.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, subarrays_div_by_k(INTS(4, 5, 0, -2, -3, 1), 5));
    CHECK_INT(0, subarrays_div_by_k(INTS(5), 9));
    CHECK_INT(2, subarrays_div_by_k(INTS(-1, 2, 9), 2));
    CHECK_INT(6, subarrays_div_by_k(INTS(0, 0, 0), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
