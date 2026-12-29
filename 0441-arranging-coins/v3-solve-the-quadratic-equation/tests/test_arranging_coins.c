#include "arranging_coins.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, arrange_coins(5));
    CHECK_INT(3, arrange_coins(8));
    CHECK_INT(1, arrange_coins(1));
    CHECK_INT(65535, arrange_coins(2147483647));
    CHECK_INT(4, arrange_coins(10));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
