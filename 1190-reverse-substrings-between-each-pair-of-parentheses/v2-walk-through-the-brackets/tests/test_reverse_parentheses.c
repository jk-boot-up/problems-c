#include "reverse_parentheses.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("dcba", reverse_parentheses("(abcd)"));
    CHECK_STR_FREE("iloveu", reverse_parentheses("(u(love)i)"));
    CHECK_STR_FREE("leetcode", reverse_parentheses("(ed(et(oc))el)"));
    CHECK_STR_FREE("abc", reverse_parentheses("abc"));
    CHECK_STR_FREE("abfedcg", reverse_parentheses("ab(cdef)g"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
