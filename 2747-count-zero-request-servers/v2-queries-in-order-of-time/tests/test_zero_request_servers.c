#include "zero_request_servers.h"
#include "test.h"

TEST(examples) {
    int out[3];
    count_servers(3, ROWS(2, {1, 3}, {2, 6}, {1, 5}), 5, INTS(10, 11), out);
    CHECK_ARR(out, 2, 1, 2);
    count_servers(3, ROWS(2, {2, 4}, {2, 1}, {1, 2}, {3, 1}), 2, INTS(3, 4), out);
    CHECK_ARR(out, 2, 0, 1);
    count_servers(2, ROWS(2, {1, 3}, {2, 9}, {1, 8}), 2, INTS(4, 6, 10), out);
    CHECK_ARR(out, 3, 1, 2, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
