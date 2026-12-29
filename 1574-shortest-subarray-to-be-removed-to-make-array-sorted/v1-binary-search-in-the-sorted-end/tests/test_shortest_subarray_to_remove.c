#include "shortest_subarray_to_remove.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_length_of_shortest_subarray(INTS(1, 2, 3, 10, 4, 2, 3, 5)));
    CHECK_INT(4, find_length_of_shortest_subarray(INTS(5, 4, 3, 2, 1)));
    CHECK_INT(0, find_length_of_shortest_subarray(INTS(1, 2, 3)));
    CHECK_INT(1, find_length_of_shortest_subarray(INTS(1, 3, 2, 4)));
    CHECK_INT(0, find_length_of_shortest_subarray(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
