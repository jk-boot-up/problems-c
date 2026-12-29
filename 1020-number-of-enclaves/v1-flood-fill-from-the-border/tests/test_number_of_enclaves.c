#include "number_of_enclaves.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, num_enclaves(GRID(4, {0, 0, 0, 0}, {1, 0, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0})));
    CHECK_INT(0, num_enclaves(GRID(4, {0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0})));
    CHECK_INT(0, num_enclaves(GRID(1, {1})));
    CHECK_INT(1, num_enclaves(GRID(3, {0, 0, 0}, {0, 1, 0}, {0, 0, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
