#include "degree_of_array.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_shortest_sub_array(INTS(1, 2, 2, 3, 1)));
    CHECK_INT(6, find_shortest_sub_array(INTS(1, 2, 2, 3, 1, 4, 2)));
    CHECK_INT(1, find_shortest_sub_array(INTS(7)));
    CHECK_INT(1, find_shortest_sub_array(INTS(1, 2, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
