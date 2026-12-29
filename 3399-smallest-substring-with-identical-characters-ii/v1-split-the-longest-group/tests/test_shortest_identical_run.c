#include "shortest_identical_run.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_length("000001", 1));
    CHECK_INT(1, min_length("0000", 2));
    CHECK_INT(1, min_length("0101", 0));
    CHECK_INT(2, min_length("0011", 1));
    CHECK_INT(3, min_length("0000000111", 1));
    CHECK_INT(7, min_length("0000000", 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
