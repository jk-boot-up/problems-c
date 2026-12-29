#include "minimum_trip_time.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, minimum_time(INTS(1, 2, 3), 5));
    CHECK_INT(2, minimum_time(INTS(2), 1));
    CHECK_INT(1000000, minimum_time(INTS(10000000, 1000), 1000));
    CHECK_INT(25, minimum_time(INTS(5, 10, 10), 9));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
