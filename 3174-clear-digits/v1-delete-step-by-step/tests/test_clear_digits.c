#include "clear_digits.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("abc", clear_digits("abc"));
    CHECK_STR_FREE("", clear_digits("cb34"));
    CHECK_STR_FREE("ae", clear_digits("ab1cd23e"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
