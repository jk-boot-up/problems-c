#include "allocate_mailboxes.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, min_distance(INTS(1, 4, 8, 10, 20), 3));
    CHECK_INT(9, min_distance(INTS(2, 3, 5, 12, 18), 2));
    CHECK_INT(8, min_distance(INTS(7, 4, 6, 1), 1));
    CHECK_INT(0, min_distance(INTS(3, 6, 14, 10), 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
