#include "longest_string_chain.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, longest_str_chain(STRS("a", "b", "ba", "bca", "bda", "bdca")));
    CHECK_INT(5, longest_str_chain(STRS("xbc", "pcxbcf", "xb", "cxbc", "pcxbc")));
    CHECK_INT(1, longest_str_chain(STRS("abcd", "dbqca")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
