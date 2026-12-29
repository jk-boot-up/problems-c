#include "distribute_money.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, dist_money(20, 3));
    CHECK_INT(2, dist_money(16, 2));
    CHECK_INT(-1, dist_money(2, 3));
    CHECK_INT(1, dist_money(17, 2));
    CHECK_INT(0, dist_money(12, 2));
    CHECK_INT(0, dist_money(3, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
