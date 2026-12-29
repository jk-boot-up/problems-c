#include "first_missing_positive.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, first_missing_positive(INTS(1, 2, 0)));
    CHECK_INT(2, first_missing_positive(INTS(3, 4, -1, 1)));
    CHECK_INT(1, first_missing_positive(INTS(7, 8, 9, 11, 12)));
}

TEST(duplicates_and_full) {
    CHECK_INT(2, first_missing_positive(INTS(1, 1)));
    CHECK_INT(4, first_missing_positive(INTS(3, 1, 2)));
}

int main(void) {
    RUN(examples);
    RUN(duplicates_and_full);
    return test_failures != 0;
}
