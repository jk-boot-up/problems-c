#include "hills_and_valleys.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, count_hill_valley(INTS(2, 4, 1, 1, 6, 5)));
    CHECK_INT(0, count_hill_valley(INTS(6, 6, 5, 5, 4, 1)));
    CHECK_INT(0, count_hill_valley(INTS(1, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
