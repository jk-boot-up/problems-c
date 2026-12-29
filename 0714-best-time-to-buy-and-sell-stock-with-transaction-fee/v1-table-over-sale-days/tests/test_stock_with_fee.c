#include "stock_with_fee.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, max_profit(INTS(1, 3, 2, 8, 4, 9), 2));
    CHECK_INT(6, max_profit(INTS(1, 3, 7, 5, 10, 3), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
