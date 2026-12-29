#include "permutation_in_string.h"
#include "test.h"

TEST(checks) {
    CHECK(check_inclusion("ab", "eidbaooo"));
    CHECK(!check_inclusion("ab", "eidboaoo"));
    CHECK(check_inclusion("adc", "dcda"));
    CHECK(!check_inclusion("abc", "ab"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
