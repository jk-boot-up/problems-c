#include "connect_network.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, make_connected(4, ROWS(2, {0, 1}, {0, 2}, {1, 2})));
    CHECK_INT(2, make_connected(6, ROWS(2, {0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3})));
    CHECK_INT(-1, make_connected(6, ROWS(2, {0, 1}, {0, 2}, {0, 3}, {1, 2})));
    CHECK_INT(0, make_connected(1, NULL, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
