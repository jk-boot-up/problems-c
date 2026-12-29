#include "stock_with_cooldown.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_profit(INTS(1, 2, 3, 0, 2)));
    CHECK_INT(0, max_profit(INTS(1)));
    CHECK_INT(3, max_profit(INTS(2, 1, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
