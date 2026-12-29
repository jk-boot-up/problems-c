#include "substrings_with_all_three.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, number_of_substrings("abcabc"));
    CHECK_INT(3, number_of_substrings("aaacb"));
    CHECK_INT(1, number_of_substrings("abc"));
    CHECK_INT(0, number_of_substrings("aabb"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
