#include "palindrome_insertions.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, min_insertions("zzazz"));
    CHECK_INT(2, min_insertions("mbadm"));
    CHECK_INT(5, min_insertions("leetcode"));
    CHECK_INT(0, min_insertions("a"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
