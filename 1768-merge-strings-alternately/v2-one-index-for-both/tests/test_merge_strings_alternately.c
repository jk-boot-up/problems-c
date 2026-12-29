#include "merge_strings_alternately.h"
#include "test.h"

TEST(merges) {
    CHECK_STR_FREE("apbqcr", merge_alternately("abc", "pqr"));
    CHECK_STR_FREE("apbqrs", merge_alternately("ab", "pqrs"));
    CHECK_STR_FREE("apbqcd", merge_alternately("abcd", "pq"));
}

int main(void) {
    RUN(merges);
    return test_failures != 0;
}
