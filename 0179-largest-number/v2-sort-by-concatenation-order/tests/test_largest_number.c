#include "largest_number.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("210", largest_number(INTS(10, 2)));
    CHECK_STR_FREE("9534330", largest_number(INTS(3, 30, 34, 5, 9)));
    CHECK_STR_FREE("0", largest_number(INTS(0, 0)));
    CHECK_STR_FREE("1", largest_number(INTS(1)));
    CHECK_STR_FREE("43243432", largest_number(INTS(432, 43243)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
