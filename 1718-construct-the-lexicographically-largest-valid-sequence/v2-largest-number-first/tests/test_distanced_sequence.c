#include "distanced_sequence.h"
#include "test.h"

TEST(examples) {
    int out[9];
    construct_distanced_sequence(3, out);
    CHECK_ARR(out, 5, 3, 1, 2, 3, 2);
    construct_distanced_sequence(5, out);
    CHECK_ARR(out, 9, 5, 3, 1, 4, 3, 5, 2, 4, 2);
    construct_distanced_sequence(1, out);
    CHECK_ARR(out, 1, 1);
    construct_distanced_sequence(2, out);
    CHECK_ARR(out, 3, 2, 1, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
