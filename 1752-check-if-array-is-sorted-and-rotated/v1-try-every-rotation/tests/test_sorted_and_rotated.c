#include "sorted_and_rotated.h"
#include "test.h"

TEST(examples) {
    CHECK(check(INTS(3, 4, 5, 1, 2)));
    CHECK(!check(INTS(2, 1, 3, 4)));
    CHECK(check(INTS(1, 2, 3)));
    CHECK(check(INTS(1, 1, 1)));
    CHECK(!check(INTS(1, 3, 2, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
