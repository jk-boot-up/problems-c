#include "largest_odd_number.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("5", largest_odd_number("52"));
    CHECK_STR_FREE("", largest_odd_number("4206"));
    CHECK_STR_FREE("35427", largest_odd_number("35427"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
