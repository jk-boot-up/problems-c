#include "search_rotated_array_ii.h"
#include "test.h"

TEST(examples) {
    CHECK(search(INTS(2, 5, 6, 0, 0, 1, 2), 0));
    CHECK(!search(INTS(2, 5, 6, 0, 0, 1, 2), 3));
    CHECK(search(INTS(1, 0, 1, 1, 1), 0));
    CHECK(!search(INTS(1), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
