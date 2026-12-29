#include "rearrange_binary_string.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, seconds_to_remove_occurrences("0110101"));
    CHECK_INT(0, seconds_to_remove_occurrences("11100"));
    CHECK_INT(3, seconds_to_remove_occurrences("0001"));
    CHECK_INT(3, seconds_to_remove_occurrences("0111"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
