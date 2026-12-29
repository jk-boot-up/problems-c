#include "one_bit_character.h"
#include "test.h"

TEST(examples) {
    CHECK(is_one_bit_character(INTS(1, 0, 0)));
    CHECK(!is_one_bit_character(INTS(1, 1, 1, 0)));
    CHECK(is_one_bit_character(INTS(0)));
    CHECK(!is_one_bit_character(INTS(0, 1, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
