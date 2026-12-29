#include "largest_at_least_twice.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, dominant_index(INTS(3, 6, 1, 0)));
    CHECK_INT(-1, dominant_index(INTS(1, 2, 3, 4)));
    CHECK_INT(0, dominant_index(INTS(1, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
