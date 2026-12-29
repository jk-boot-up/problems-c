#include "next_greater_element_i.h"
#include "test.h"

TEST(examples) {
    int out[3];
    next_greater_element(INTS(4, 1, 2), INTS(1, 3, 4, 2), out);
    CHECK_ARR(out, 3, -1, 3, -1);
    next_greater_element(INTS(2, 4), INTS(1, 2, 3, 4), out);
    CHECK_ARR(out, 2, 3, -1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
