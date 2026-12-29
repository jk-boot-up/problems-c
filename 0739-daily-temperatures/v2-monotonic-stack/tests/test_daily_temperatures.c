#include "daily_temperatures.h"
#include "test.h"

TEST(examples) {
    int out[8];
    daily_temperatures(INTS(73, 74, 75, 71, 69, 72, 76, 73), out);
    CHECK_ARR(out, 8, 1, 1, 4, 2, 1, 1, 0, 0);
    daily_temperatures(INTS(30, 40, 50, 60), out);
    CHECK_ARR(out, 4, 1, 1, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
