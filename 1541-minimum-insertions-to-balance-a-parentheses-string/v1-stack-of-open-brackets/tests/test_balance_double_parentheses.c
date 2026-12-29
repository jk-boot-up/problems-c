#include "balance_double_parentheses.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_insertions("(()))"));
    CHECK_INT(0, min_insertions("())"));
    CHECK_INT(3, min_insertions("))())("));
    CHECK_INT(5, min_insertions(")))))))"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
