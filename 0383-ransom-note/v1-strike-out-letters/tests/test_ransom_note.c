#include "ransom_note.h"
#include "test.h"

TEST(checks) {
    CHECK(!can_construct("a", "b"));
    CHECK(!can_construct("aa", "ab"));
    CHECK(can_construct("aa", "aab"));
    CHECK(can_construct("abc", "cbaxyz"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
