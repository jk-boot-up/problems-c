#include "pattern132.h"
#include "test.h"

TEST(examples) {
    CHECK(!find132pattern(INTS(1, 2, 3, 4)));
    CHECK(find132pattern(INTS(3, 1, 4, 2)));
    CHECK(find132pattern(INTS(-1, 3, 2, 0)));
    CHECK(!find132pattern(INTS(1, 0, 1, -4, -3)));
    CHECK(find132pattern(INTS(3, 5, 0, 3, 4)));
    CHECK(!find132pattern(INTS(1)));
    CHECK(!find132pattern(INTS(INT_MIN, INT_MIN)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
