#include "palindrome_partitioning_ii.h"
#include "test.h"

TEST(cuts) {
    CHECK_INT(1, min_cut("aab"));
    CHECK_INT(0, min_cut("a"));
    CHECK_INT(1, min_cut("ab"));
    CHECK_INT(0, min_cut("abccba"));
    CHECK_INT(1, min_cut("abacdc"));
}

int main(void) {
    RUN(cuts);
    return test_failures != 0;
}
