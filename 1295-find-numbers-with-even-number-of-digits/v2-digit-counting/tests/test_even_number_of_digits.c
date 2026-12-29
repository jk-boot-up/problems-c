#include "even_number_of_digits.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_numbers(INTS(12, 345, 2, 6, 7896)));
    CHECK_INT(1, find_numbers(INTS(555, 901, 482, 1771)));
    CHECK_INT(1, find_numbers(INTS(100000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
