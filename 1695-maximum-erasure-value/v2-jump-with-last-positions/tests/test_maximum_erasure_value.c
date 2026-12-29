#include "maximum_erasure_value.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(17, maximum_unique_subarray(INTS(4, 2, 4, 5, 6)));
    CHECK_INT(8, maximum_unique_subarray(INTS(5, 2, 1, 2, 5, 2, 1, 2, 5)));
    CHECK_INT(7, maximum_unique_subarray(INTS(7, 7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
