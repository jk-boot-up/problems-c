#include "bulb_switcher.h"
#include "test.h"

TEST(bulbs) {
    int cases[][2] = {{0, 0}, {1, 1}, {3, 1}, {4, 2}, {10, 3}, {99, 9}, {100, 10}, {1000000000, 31622}};
    for (int i = 0; i < 8; i++) CHECK_INT(cases[i][1], bulb_switch(cases[i][0]));
}

TEST(matches_simulation) {
    for (int n = 0; n <= 60; n++) {
        bool on[61] = {0};
        int count = 0;
        for (int i = 1; i <= n; i++) {
            for (int k = i; k <= n; k += i) on[k] = !on[k];
        }
        for (int k = 1; k <= n; k++) count += on[k];
        CHECK_INT(count, bulb_switch(n));
    }
}

int main(void) {
    RUN(bulbs);
    RUN(matches_simulation);
    return test_failures != 0;
}
