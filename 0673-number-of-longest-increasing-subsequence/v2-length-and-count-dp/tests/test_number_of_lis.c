#include "number_of_lis.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_number_of_lis(INTS(1, 3, 5, 4, 7)));
    CHECK_INT(5, find_number_of_lis(INTS(2, 2, 2, 2, 2)));
    CHECK_INT(3, find_number_of_lis(INTS(1, 2, 4, 3, 5, 4, 7, 2)));
    CHECK_INT(1, find_number_of_lis(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
