#include "final_prices.h"
#include "test.h"

TEST(examples) {
    int out[5];
    final_prices(INTS(8, 4, 6, 2, 3), out);
    CHECK_ARR(out, 5, 4, 2, 4, 2, 3);
    final_prices(INTS(1, 2, 3, 4, 5), out);
    CHECK_ARR(out, 5, 1, 2, 3, 4, 5);
    final_prices(INTS(10, 1, 1, 6), out);
    CHECK_ARR(out, 4, 9, 0, 1, 6);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
