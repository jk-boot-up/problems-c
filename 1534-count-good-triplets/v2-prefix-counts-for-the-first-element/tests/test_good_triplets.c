#include "good_triplets.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, count_good_triplets(INTS(3, 0, 1, 1, 9, 7), 7, 2, 3));
    CHECK_INT(0, count_good_triplets(INTS(1, 1, 2, 2, 3), 0, 0, 1));
    CHECK_INT(4, count_good_triplets(INTS(5, 5, 5, 5), 0, 0, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
