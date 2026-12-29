#include "valid_mountain.h"
#include "test.h"

TEST(examples) {
    CHECK(!valid_mountain_array(INTS(2, 1)));
    CHECK(!valid_mountain_array(INTS(3, 5, 5)));
    CHECK(valid_mountain_array(INTS(0, 3, 2, 1)));
    CHECK(!valid_mountain_array(INTS(1, 2, 3)));
    CHECK(!valid_mountain_array(INTS(5)));
    CHECK(!valid_mountain_array(INTS(1, 3, 2, 4, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
