#include "longest_continuous_increasing.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_length_of_lcis(INTS(1, 3, 5, 4, 7)));
    CHECK_INT(1, find_length_of_lcis(INTS(2, 2, 2, 2, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
