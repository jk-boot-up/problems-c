#include "palindrome_moves.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_moves_to_make_palindrome("aabb"));
    CHECK_INT(2, min_moves_to_make_palindrome("letelt"));
    CHECK_INT(0, min_moves_to_make_palindrome("a"));
    CHECK_INT(4, min_moves_to_make_palindrome("caabb"));
    CHECK_INT(1, min_moves_to_make_palindrome("aab"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
