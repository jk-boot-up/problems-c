#include "good_substrings_of_three.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, count_good_substrings("xyzzaz"));
    CHECK_INT(4, count_good_substrings("aababcabc"));
    CHECK_INT(0, count_good_substrings("ab"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
