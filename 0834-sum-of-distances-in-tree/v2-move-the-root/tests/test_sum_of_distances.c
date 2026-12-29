#include "sum_of_distances.h"
#include "test.h"

TEST(examples) {
    int out[6];
    sum_of_distances_in_tree(6, (int[][2]){{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}}, out);
    CHECK_ARR(out, 6, 8, 12, 6, 10, 10, 10);
    sum_of_distances_in_tree(1, NULL, out);
    CHECK_ARR(out, 1, 0);
    sum_of_distances_in_tree(2, (int[][2]){{1, 0}}, out);
    CHECK_ARR(out, 2, 1, 1);
    sum_of_distances_in_tree(4, (int[][2]){{0, 1}, {1, 2}, {0, 3}}, out);
    CHECK_ARR(out, 4, 4, 4, 6, 6);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
