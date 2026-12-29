#include "fruit_into_baskets.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, total_fruit(INTS(1, 2, 1)));
    CHECK_INT(3, total_fruit(INTS(0, 1, 2, 2)));
    CHECK_INT(4, total_fruit(INTS(1, 2, 3, 2, 2)));
    CHECK_INT(5, total_fruit(INTS(3, 3, 3, 1, 2, 1, 1, 2, 3, 3, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
