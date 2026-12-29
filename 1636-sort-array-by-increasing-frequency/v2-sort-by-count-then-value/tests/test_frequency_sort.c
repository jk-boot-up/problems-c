#include "frequency_sort.h"
#include "test.h"

TEST(examples) {
    int out[9];
    frequency_sort(INTS(1, 1, 2, 2, 2, 3), out);
    CHECK_ARR(out, 6, 3, 1, 1, 2, 2, 2);
    frequency_sort(INTS(2, 3, 1, 3, 2), out);
    CHECK_ARR(out, 5, 1, 3, 3, 2, 2);
    frequency_sort(INTS(-1, 1, -6, 4, 5, -6, 1, 4, 1), out);
    CHECK_ARR(out, 9, 5, -1, 4, 4, -6, -6, 1, 1, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
