#include "highest_altitude.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, largest_altitude(INTS(-5, 1, 5, 0, -7)));
    CHECK_INT(0, largest_altitude(INTS(-4, -3, -2, -1, 4, 3, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
