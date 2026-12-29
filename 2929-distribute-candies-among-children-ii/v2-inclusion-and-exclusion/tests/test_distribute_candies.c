#include "distribute_candies.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, distribute_candies(5, 2));
    CHECK_INT(10, distribute_candies(3, 3));
    CHECK_INT(0, distribute_candies(7, 2));
    CHECK_INT(500001500001, distribute_candies(1000000, 1000000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
