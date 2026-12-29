#include "fruits_into_baskets.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, num_of_unplaced_fruits((int[]){4, 2, 5}, INTS(3, 5, 4)));
    CHECK_INT(0, num_of_unplaced_fruits((int[]){3, 6, 1}, INTS(6, 4, 7)));
    CHECK_INT(1, num_of_unplaced_fruits((int[]){9}, INTS(8)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
