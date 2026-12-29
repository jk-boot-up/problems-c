#include "expression_add_operators.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[1*2*3,1+2+3]", add_operators("123", 6));
    CHECK_STRVEC_ANY("[2*3+2,2+3*2]", add_operators("232", 8));
    CHECK_STRVEC_ANY("[1*0+5,10-5]", add_operators("105", 5));
    CHECK_STRVEC_ANY("[0*0,0+0,0-0]", add_operators("00", 0));
    CHECK_STRVEC_ANY("[]", add_operators("3456237490", 9191));
}

TEST(big_number_without_overflow) {
    CHECK_STRVEC_ANY("[2147483647]", add_operators("2147483647", INT_MAX));
}

int main(void) {
    RUN(examples);
    RUN(big_number_without_overflow);
    return test_failures != 0;
}
