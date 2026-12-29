#include "power_of_four.h"
#include "test.h"

TEST(check) {
    int powers[] = {1, 4, 16, 1073741824}, others[] = {2, 8, 5, 0, -4, INT_MIN};
    for (int i = 0; i < 4; i++) CHECK(is_power_of_four(powers[i]));
    for (int i = 0; i < 6; i++) CHECK(!is_power_of_four(others[i]));
}

int main(void) {
    RUN(check);
    return test_failures != 0;
}
