#include "longest_repeating_replacement.h"
#include "test.h"

TEST(lengths) {
    CHECK_INT(4, character_replacement("ABAB", 2));
    CHECK_INT(4, character_replacement("AABABBA", 1));
    CHECK_INT(1, character_replacement("A", 0));
    CHECK_INT(2, character_replacement("ABCDE", 1));
}

int main(void) {
    RUN(lengths);
    return test_failures != 0;
}
