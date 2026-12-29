#include "connectable_servers.h"
#include "test.h"

TEST(examples) {
    int out[7];
    count_pairs_of_connectable_servers(ROWS(3, {0, 1, 1}, {1, 2, 5}, {2, 3, 13}, {3, 4, 9}, {4, 5, 2}), 1, out);
    CHECK_ARR(out, 6, 0, 4, 6, 6, 4, 0);
    count_pairs_of_connectable_servers(ROWS(3, {0, 6, 3}, {6, 5, 3}, {0, 3, 1}, {3, 2, 7}, {3, 1, 6}, {3, 4, 2}), 3, out);
    CHECK_ARR(out, 7, 2, 0, 0, 0, 0, 0, 2);
    count_pairs_of_connectable_servers(ROWS(3, {0, 1, 4}), 2, out);
    CHECK_ARR(out, 2, 0, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
