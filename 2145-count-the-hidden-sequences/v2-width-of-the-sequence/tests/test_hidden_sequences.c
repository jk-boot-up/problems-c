#include "hidden_sequences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, number_of_arrays(INTS(1, -3, 4), 1, 6));
    CHECK_INT(4, number_of_arrays(INTS(3, -4, 5, 1, -2), -4, 5));
    CHECK_INT(0, number_of_arrays(INTS(4, -7, 2), 3, 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
