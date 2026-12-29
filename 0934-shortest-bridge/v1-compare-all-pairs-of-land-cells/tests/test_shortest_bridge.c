#include "shortest_bridge.h"
#include "test.h"

TEST(examples) {
    int one[2][2] = {{0, 1}, {1, 0}}, two[3][3] = {{0, 1, 0}, {0, 0, 0}, {0, 0, 1}};
    int three[5][5] = {{1, 1, 1, 1, 1}, {1, 0, 0, 0, 1}, {1, 0, 1, 0, 1}, {1, 0, 0, 0, 1}, {1, 1, 1, 1, 1}};
    int four[4][4] = {{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 0, 1, 1}};
    CHECK_INT(1, shortest_bridge(2, one));
    CHECK_INT(2, shortest_bridge(3, two));
    CHECK_INT(1, shortest_bridge(5, three));
    CHECK_INT(3, shortest_bridge(4, four));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
