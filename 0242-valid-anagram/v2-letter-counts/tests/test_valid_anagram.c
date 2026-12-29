#include "valid_anagram.h"
#include "test.h"

TEST(checks) {
    CHECK(is_anagram("anagram", "nagaram"));
    CHECK(!is_anagram("rat", "car"));
    CHECK(!is_anagram("a", "ab"));
    CHECK(is_anagram("listen", "silent"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
