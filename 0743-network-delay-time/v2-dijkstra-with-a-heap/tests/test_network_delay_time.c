#include "network_delay_time.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, network_delay_time(ROWS(3, {2, 1, 1}, {2, 3, 1}, {3, 4, 1}), 4, 2));
    CHECK_INT(1, network_delay_time(ROWS(3, {1, 2, 1}), 2, 1));
    CHECK_INT(-1, network_delay_time(ROWS(3, {1, 2, 1}), 2, 2));
}

TEST(shorter_indirect_path) {
    CHECK_INT(3, network_delay_time(ROWS(3, {1, 2, 5}, {1, 3, 1}, {3, 2, 2}), 3, 1));
}

int main(void) {
    RUN(examples);
    RUN(shorter_indirect_path);
    return test_failures != 0;
}
