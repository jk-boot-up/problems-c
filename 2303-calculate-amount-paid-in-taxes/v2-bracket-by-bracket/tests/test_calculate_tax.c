#include "calculate_tax.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(2.65, calculate_tax(ROWS(2, {3, 50}, {7, 10}, {12, 25}), 10));
    CHECK_NEAR(0.25, calculate_tax(ROWS(2, {1, 0}, {4, 25}, {5, 50}), 2));
    CHECK_NEAR(0.0, calculate_tax(ROWS(2, {2, 50}), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
