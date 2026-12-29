#include "min_edge_reversals.h"
#include "test.h"

TEST(examples) {
    int answer[4];
    min_edge_reversals(4, (int[][2]){{2, 0}, {2, 1}, {1, 3}}, answer);
    CHECK_ARR(answer, 4, 1, 1, 0, 2);
    min_edge_reversals(3, (int[][2]){{1, 2}, {2, 0}}, answer);
    CHECK_ARR(answer, 3, 2, 0, 1);
    min_edge_reversals(2, (int[][2]){{0, 1}}, answer);
    CHECK_ARR(answer, 2, 0, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
