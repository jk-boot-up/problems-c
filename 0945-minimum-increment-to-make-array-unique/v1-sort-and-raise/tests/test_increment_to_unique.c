#include "increment_to_unique.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_increment_for_unique(INTS(1, 2, 2)));
    CHECK_INT(6, min_increment_for_unique(INTS(3, 2, 1, 2, 1, 7)));
    CHECK_INT(0, min_increment_for_unique(INTS(5)));
    CHECK_INT(6, min_increment_for_unique(INTS(4, 4, 4, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
