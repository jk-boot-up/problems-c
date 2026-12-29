#include "distinct_subsequences.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(3, num_distinct("rabbbit", "rabbit"));
    CHECK_INT(5, num_distinct("babgbag", "bag"));
    CHECK_INT(0, num_distinct("abc", "abcd"));
    CHECK_INT(3, num_distinct("aaa", "a"));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
