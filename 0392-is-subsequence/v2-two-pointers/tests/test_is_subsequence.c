#include "is_subsequence.h"
#include "test.h"

TEST(found) {
    CHECK(is_subsequence("abc", "ahbgdc"));
}

TEST(not_found) {
    CHECK(!is_subsequence("axc", "ahbgdc"));
}

TEST(empty_is_always_subsequence) {
    CHECK(is_subsequence("", "abc"));
}

int main(void) {
    RUN(found);
    RUN(not_found);
    RUN(empty_is_always_subsequence);
    return test_failures != 0;
}
