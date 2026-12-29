#include "average_salary.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(2500.0, average(INTS(4000, 3000, 1000, 2000)));
    CHECK_NEAR(2000.0, average(INTS(1000, 2000, 3000)));
    CHECK_NEAR(3500.0, average(INTS(6000, 5000, 4000, 3000, 2000, 1000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
