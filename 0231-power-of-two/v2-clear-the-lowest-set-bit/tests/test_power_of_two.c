#include "power_of_two.h"
#include "test.h"

TEST(check) {
    int powers[] = {1, 2, 16, 1073741824}, others[] = {3, 0, -16, INT_MIN, INT_MAX};
    for (int i = 0; i < 4; i++) CHECK(is_power_of_two(powers[i]));
    for (int i = 0; i < 5; i++) CHECK(!is_power_of_two(others[i]));
}

int main(void) {
    RUN(check);
    return test_failures != 0;
}
