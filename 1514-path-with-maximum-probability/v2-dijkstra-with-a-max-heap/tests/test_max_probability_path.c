#include "max_probability_path.h"
#include "test.h"

TEST(examples) {
    int e[][2] = {{0, 1}, {1, 2}, {0, 2}}, square[][2] = {{0, 1}, {1, 3}, {0, 2}, {2, 3}};
    CHECK_NEAR(0.25, max_probability(3, e, 3, (double[]){0.5, 0.5, 0.2}, 0, 2));
    CHECK_NEAR(0.3, max_probability(3, e, 3, (double[]){0.5, 0.5, 0.3}, 0, 2));
    CHECK_NEAR(0.0, max_probability(3, e, 1, (double[]){0.5}, 0, 2));
    CHECK_NEAR(0.72, max_probability(4, square, 4, (double[]){0.9, 0.8, 0.95, 0.7}, 0, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
