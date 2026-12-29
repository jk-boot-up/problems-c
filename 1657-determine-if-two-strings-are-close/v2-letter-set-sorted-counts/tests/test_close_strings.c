#include "close_strings.h"
#include "test.h"

TEST(checks) {
    CHECK(close_strings("abc", "bca"));
    CHECK(!close_strings("a", "aa"));
    CHECK(close_strings("cabbba", "abbccc"));
    CHECK(!close_strings("uau", "ssx"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
