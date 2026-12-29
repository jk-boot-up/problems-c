#include "distribute_elements.h"
#include "test.h"

TEST(examples) {
    int out[4];
    result_array(INTS(2, 1, 3), out);
    CHECK_ARR(out, 3, 2, 3, 1);
    result_array(INTS(5, 4, 3, 8), out);
    CHECK_ARR(out, 4, 5, 3, 4, 8);
    result_array(INTS(1, 2, 3, 4), out);
    CHECK_ARR(out, 4, 1, 2, 3, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
