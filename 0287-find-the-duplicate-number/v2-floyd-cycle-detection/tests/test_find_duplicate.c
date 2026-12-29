#include "find_duplicate.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_duplicate(INTS(1, 3, 4, 2, 2)));
    CHECK_INT(3, find_duplicate(INTS(3, 1, 3, 4, 2)));
    CHECK_INT(3, find_duplicate(INTS(3, 3, 3, 3, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
