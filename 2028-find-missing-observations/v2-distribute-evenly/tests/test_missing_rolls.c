#include "missing_rolls.h"
#include "test.h"

TEST(examples) {
    int out[4];
    CHECK(missing_rolls(INTS(3, 2, 4, 3), 4, 2, out));
    CHECK_ARR(out, 2, 6, 6);
    CHECK(missing_rolls(INTS(1, 5, 6), 3, 4, out));
    CHECK_INT(9, out[0] + out[1] + out[2] + out[3]);
    for (int i = 0; i < 4; i++) CHECK(out[i] >= 1 && out[i] <= 6);
    CHECK(!missing_rolls(INTS(1, 2, 3, 4), 6, 4, out));
    CHECK(!missing_rolls(INTS(6, 6, 6), 3, 1, out));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
