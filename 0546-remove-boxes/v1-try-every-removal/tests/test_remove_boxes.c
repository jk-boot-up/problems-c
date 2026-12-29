#include "remove_boxes.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(23, remove_boxes(INTS(1, 3, 2, 2, 2, 3, 4, 3, 1)));
    CHECK_INT(9, remove_boxes(INTS(1, 1, 1)));
    CHECK_INT(1, remove_boxes(INTS(1)));
    CHECK_INT(5, remove_boxes(INTS(1, 2, 1)));
    CHECK_INT(11, remove_boxes(INTS(1, 2, 1, 3, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
