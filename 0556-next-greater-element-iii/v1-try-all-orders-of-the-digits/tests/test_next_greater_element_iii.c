#include "next_greater_element_iii.h"
#include "test.h"

TEST(next) {
    CHECK_INT(21, next_greater_element(12));
    CHECK_INT(-1, next_greater_element(21));
    CHECK_INT(-1, next_greater_element(2147483486));
    CHECK_INT(230412, next_greater_element(230241));
    CHECK_INT(-1, next_greater_element(1999999999));
}

int main(void) {
    RUN(next);
    return test_failures != 0;
}
