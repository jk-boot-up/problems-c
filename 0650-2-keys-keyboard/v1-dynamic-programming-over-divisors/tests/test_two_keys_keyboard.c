#include "two_keys_keyboard.h"
#include "test.h"

TEST(steps) {
    int cases[][2] = {{1, 0}, {2, 2}, {3, 3}, {4, 4}, {6, 5}, {9, 6}, {997, 997}, {1000, 21}};
    for (int i = 0; i < 8; i++) CHECK_INT(cases[i][1], min_steps(cases[i][0]));
}

int main(void) {
    RUN(steps);
    return test_failures != 0;
}
