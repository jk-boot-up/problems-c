#include "reordered_power_of_two.h"
#include "test.h"

TEST(examples) {
    CHECK(reordered_power_of_2(1));
    CHECK(!reordered_power_of_2(10));
    CHECK(reordered_power_of_2(61));
    CHECK(reordered_power_of_2(821));
    CHECK(!reordered_power_of_2(1000000000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
