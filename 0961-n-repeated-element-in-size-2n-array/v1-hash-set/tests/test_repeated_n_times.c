#include "repeated_n_times.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, repeated_n_times(INTS(1, 2, 3, 3)));
    CHECK_INT(2, repeated_n_times(INTS(2, 1, 2, 5, 3, 2)));
    CHECK_INT(5, repeated_n_times(INTS(5, 1, 5, 2, 5, 3, 5, 4)));
    CHECK_INT(9, repeated_n_times(INTS(9, 5, 6, 9)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
