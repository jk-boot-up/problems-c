#include "next_greater_element_ii.h"
#include "test.h"

TEST(examples) {
    int out[5];
    next_greater_elements(INTS(1, 2, 1), out);
    CHECK_ARR(out, 3, 2, -1, 2);
    next_greater_elements(INTS(1, 2, 3, 4, 3), out);
    CHECK_ARR(out, 5, 2, 3, 4, -1, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
