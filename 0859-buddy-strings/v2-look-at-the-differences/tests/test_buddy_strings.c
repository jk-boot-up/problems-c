#include "buddy_strings.h"
#include "test.h"

TEST(examples) {
    CHECK(buddy_strings("ab", "ba"));
    CHECK(!buddy_strings("ab", "ab"));
    CHECK(buddy_strings("aa", "aa"));
    CHECK(!buddy_strings("abc", "abd"));
    CHECK(!buddy_strings("abcd", "badc"));
    CHECK(!buddy_strings("a", "ab"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
