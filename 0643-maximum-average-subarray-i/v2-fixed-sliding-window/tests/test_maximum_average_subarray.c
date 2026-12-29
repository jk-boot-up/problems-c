#include "maximum_average_subarray.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(12.75, find_max_average(INTS(1, 12, -5, -6, 50, 3), 4));
    CHECK_NEAR(5.0, find_max_average(INTS(5), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
