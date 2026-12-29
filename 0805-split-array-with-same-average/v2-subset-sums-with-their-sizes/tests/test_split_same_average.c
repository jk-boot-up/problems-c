#include "split_same_average.h"
#include "test.h"

TEST(examples) {
    CHECK(split_array_same_average(INTS(1, 2, 3, 4, 5, 6, 7, 8)));
    CHECK(!split_array_same_average(INTS(3, 1)));
    CHECK(!split_array_same_average(INTS(5)));
    CHECK(split_array_same_average(INTS(5, 3, 11, 19, 2)));
    CHECK(!split_array_same_average(INTS(0, 0, 1)));
    CHECK(split_array_same_average(INTS(0, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
