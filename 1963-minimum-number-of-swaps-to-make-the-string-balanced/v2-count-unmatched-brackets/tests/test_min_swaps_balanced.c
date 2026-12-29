#include "min_swaps_balanced.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_swaps("][]["));
    CHECK_INT(2, min_swaps("]]][[["));
    CHECK_INT(0, min_swaps("[]"));
    CHECK_INT(1, min_swaps("]][["));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
