#include "champagne_tower.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(0.0, champagne_tower(1, 1, 1));
    CHECK_NEAR(0.5, champagne_tower(2, 1, 1));
    CHECK_NEAR(1.0, champagne_tower(100000009, 33, 17));
    CHECK_NEAR(0.25, champagne_tower(4, 2, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
