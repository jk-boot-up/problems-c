#include "least_unique_integers.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, find_least_num_of_unique_ints(INTS(5, 5, 4), 1));
    CHECK_INT(2, find_least_num_of_unique_ints(INTS(4, 3, 1, 1, 3, 3, 2), 3));
    CHECK_INT(0, find_least_num_of_unique_ints(INTS(1, 1), 2));
    CHECK_INT(3, find_least_num_of_unique_ints(INTS(1, 2, 3), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
