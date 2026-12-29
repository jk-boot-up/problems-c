#include "min_taps_to_water_garden.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_taps(5, (const int[]){3, 4, 1, 1, 0, 0}));
    CHECK_INT(-1, min_taps(3, (const int[]){0, 0, 0, 0}));
    CHECK_INT(3, min_taps(7, (const int[]){1, 2, 1, 0, 2, 1, 0, 1}));
    CHECK_INT(2, min_taps(8, (const int[]){4, 0, 0, 0, 0, 0, 0, 0, 4}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
