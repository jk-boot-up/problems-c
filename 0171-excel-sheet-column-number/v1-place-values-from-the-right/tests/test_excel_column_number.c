#include "excel_column_number.h"
#include "test.h"

TEST(numbers) {
    CHECK_INT(1, title_to_number("A"));
    CHECK_INT(26, title_to_number("Z"));
    CHECK_INT(27, title_to_number("AA"));
    CHECK_INT(28, title_to_number("AB"));
    CHECK_INT(701, title_to_number("ZY"));
    CHECK_INT(703, title_to_number("AAA"));
    CHECK_INT(INT_MAX, title_to_number("FXSHRXW"));
}

int main(void) {
    RUN(numbers);
    return test_failures != 0;
}
