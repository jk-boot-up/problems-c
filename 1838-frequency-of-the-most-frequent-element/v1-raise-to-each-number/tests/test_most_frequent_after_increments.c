#include "most_frequent_after_increments.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_frequency(INTS(1, 2, 4), 5));
    CHECK_INT(2, max_frequency(INTS(1, 4, 8, 13), 5));
    CHECK_INT(1, max_frequency(INTS(3, 9, 6), 2));
    CHECK_INT(4, max_frequency(INTS(7, 7, 7, 7), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
