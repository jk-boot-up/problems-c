#include "power_of_three.h"
#include "test.h"

TEST(check) {
    int powers[] = {1, 3, 27, 1162261467}, others[] = {0, -1, -27, 45, 6, INT_MAX};
    for (int i = 0; i < 4; i++) CHECK(is_power_of_three(powers[i]));
    for (int i = 0; i < 6; i++) CHECK(!is_power_of_three(others[i]));
}

int main(void) {
    RUN(check);
    return test_failures != 0;
}
