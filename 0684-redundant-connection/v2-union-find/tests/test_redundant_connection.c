#include "redundant_connection.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_redundant_connection(ROWS(2, {1, 2}, {1, 3}, {2, 3})));
    CHECK_INT(3, find_redundant_connection(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
