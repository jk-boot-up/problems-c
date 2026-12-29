#include "k_closest_points.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    int one[][2] = {{1, 3}, {-2, 2}}, two[][2] = {{3, 3}, {5, -1}, {-2, 4}};
    CHECK_VEC2("[[-2,2]]", k_closest(one, 2, 1));
    CHECK_VEC2_ANY("[[-2,4],[3,3]]", k_closest(two, 3, 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
