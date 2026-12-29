#include "smallest_distinct_subsequence.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("abc", smallest_subsequence("bcabc"));
    CHECK_STR_FREE("acdb", smallest_subsequence("cbacdcbc"));
    CHECK_STR_FREE("letcod", smallest_subsequence("leetcode"));
    CHECK_STR_FREE("z", smallest_subsequence("zzz"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
