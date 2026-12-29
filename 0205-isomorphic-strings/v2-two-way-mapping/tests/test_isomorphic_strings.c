#include "isomorphic_strings.h"
#include "test.h"

TEST(checks) {
    CHECK(is_isomorphic("egg", "add"));
    CHECK(!is_isomorphic("foo", "bar"));
    CHECK(is_isomorphic("paper", "title"));
    CHECK(!is_isomorphic("badc", "baba"));
    CHECK(!is_isomorphic("ab", "aa"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
