#include "palindrome_paths.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, count_palindrome_paths(INTS(-1, 0, 0, 1, 1, 2), "acaabc"));
    CHECK_INT(10, count_palindrome_paths(INTS(-1, 0, 0, 0, 0), "aaaaa"));
    CHECK_INT(0, count_palindrome_paths(INTS(-1), "a"));
    CHECK_INT(2, count_palindrome_paths(INTS(-1, 2, 0), "xba"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
