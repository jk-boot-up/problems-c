#include "longest_different_path.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, longest_path(INTS(-1, 0, 0, 1, 1, 2), "abacbe"));
    CHECK_INT(3, longest_path(INTS(-1, 0, 0, 0), "aabc"));
    CHECK_INT(1, longest_path(INTS(-1), "z"));
    CHECK_INT(1, longest_path(INTS(-1, 0, 1), "aaa"));
    CHECK_INT(5, longest_path(INTS(-1, 0, 1, 0, 3), "abcde"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
