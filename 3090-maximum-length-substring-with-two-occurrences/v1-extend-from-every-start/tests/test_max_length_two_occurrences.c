#include "max_length_two_occurrences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, maximum_length_substring("bcbbbcba"));
    CHECK_INT(2, maximum_length_substring("aaaa"));
    CHECK_INT(6, maximum_length_substring("abcabc"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
