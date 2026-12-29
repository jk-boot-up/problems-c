#include "rabbits_in_forest.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, num_rabbits(INTS(1, 1, 2)));
    CHECK_INT(11, num_rabbits(INTS(10, 10, 10)));
    CHECK_INT(5, num_rabbits(INTS(1, 0, 1, 0, 0)));
    CHECK_INT(11, num_rabbits(INTS(2, 2, 2, 2, 2, 2, 2, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
