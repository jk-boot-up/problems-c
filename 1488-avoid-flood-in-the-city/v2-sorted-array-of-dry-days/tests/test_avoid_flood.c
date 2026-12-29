#include "avoid_flood.h"
#include "test.h"

static void valid(const int *rains, int n) {
    int out[8];
    bool full[100] = {false};
    CHECK(avoid_flood(rains, n, out));
    for (int i = 0; i < n; i++) {
        if (rains[i] > 0) {
            CHECK_INT(-1, out[i]);
            CHECK(!full[rains[i]]);
            full[rains[i]] = true;
        } else {
            CHECK(out[i] > 0 && out[i] < 100);
            full[out[i] % 100] = false;
        }
    }
}

TEST(examples) {
    int out[8];
    valid(INTS(1, 2, 3, 4));
    valid(INTS(1, 2, 0, 0, 2, 1));
    valid(INTS(69, 0, 0, 0, 69));
    valid(INTS(1, 0, 2, 0, 2, 1));
    CHECK(!avoid_flood(INTS(1, 2, 0, 1, 2), out));
    CHECK(!avoid_flood(INTS(0, 1, 1), out));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
