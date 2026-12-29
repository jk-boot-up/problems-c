#include "leetcode_bank.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, total_money(4));
    CHECK_INT(37, total_money(10));
    CHECK_INT(96, total_money(20));
    CHECK_INT(28, total_money(7));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
