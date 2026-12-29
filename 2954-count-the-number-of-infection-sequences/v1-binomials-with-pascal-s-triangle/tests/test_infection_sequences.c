#include "infection_sequences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, number_of_sequence(5, INTS(0, 4)));
    CHECK_INT(3, number_of_sequence(4, INTS(1)));
    CHECK_INT(1, number_of_sequence(3, INTS(0)));
    CHECK_INT(60, number_of_sequence(7, INTS(1, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
