#include "shortest_path_binary_matrix.h"
#include "test.h"

TEST(examples) {
    int one[2][2] = {{0, 1}, {1, 0}}, two[3][3] = {{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}, three[3][3] = {{1, 0, 0}, {1, 1, 0}, {1, 1, 0}};
    int four[1][1] = {{0}}, five[2][2] = {{0, 1}, {1, 1}};
    CHECK_INT(2, shortest_path_binary_matrix(2, one));
    CHECK_INT(4, shortest_path_binary_matrix(3, two));
    CHECK_INT(-1, shortest_path_binary_matrix(3, three));
    CHECK_INT(1, shortest_path_binary_matrix(1, four));
    CHECK_INT(-1, shortest_path_binary_matrix(2, five));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
