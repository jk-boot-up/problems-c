#include "gcd_of_array.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_gcd(INTS(2, 5, 6, 9, 10)));
    CHECK_INT(1, find_gcd(INTS(7, 5, 6, 8, 3)));
    CHECK_INT(3, find_gcd(INTS(3, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
