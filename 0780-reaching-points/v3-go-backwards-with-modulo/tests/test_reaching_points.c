#include "reaching_points.h"
#include "test.h"

TEST(examples) {
    CHECK(reaching_points(1, 1, 3, 5));
    CHECK(!reaching_points(1, 1, 2, 2));
    CHECK(reaching_points(1, 1, 1, 1));
    CHECK(reaching_points(3, 3, 12, 9));
    CHECK(!reaching_points(9, 5, 12, 8));
    CHECK(reaching_points(1, 2, 999, 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
