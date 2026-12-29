#include "longest_consecutive_sequence.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(4, longest_consecutive(INTS(100, 4, 200, 1, 3, 2)));
}

TEST(with_duplicates) {
    CHECK_INT(9, longest_consecutive(INTS(0, 3, 7, 2, 5, 8, 4, 6, 0, 1)));
}

TEST(empty) {
    CHECK_INT(0, longest_consecutive(NULL, 0));
}

int main(void) {
    RUN(example1);
    RUN(with_duplicates);
    RUN(empty);
    return test_failures != 0;
}
