#include "guess_number_two.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(16, get_money_amount(10));
    CHECK_INT(0, get_money_amount(1));
    CHECK_INT(1, get_money_amount(2));
    CHECK_INT(10, get_money_amount(7));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
