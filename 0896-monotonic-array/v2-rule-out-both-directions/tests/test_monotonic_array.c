#include "monotonic_array.h"
#include "test.h"

TEST(examples) {
    CHECK(is_monotonic(INTS(1, 2, 2, 3)));
    CHECK(is_monotonic(INTS(6, 5, 4, 4)));
    CHECK(!is_monotonic(INTS(1, 3, 2)));
    CHECK(is_monotonic(INTS(4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
