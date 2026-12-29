#include "average_pass_ratio.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(0.78333, max_average_ratio(ROWS(2, {1, 2}, {3, 5}, {2, 2}), 2));
    CHECK_NEAR(0.53485, max_average_ratio(ROWS(2, {2, 4}, {3, 9}, {4, 5}, {2, 10}), 4));
    CHECK_NEAR(1.0, max_average_ratio(ROWS(2, {3, 3}), 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
