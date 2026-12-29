#include "zigzag_conversion.h"
#include "test.h"

TEST(three_rows) {
    CHECK_STR_FREE("PAHNAPLSIIGYIR", convert("PAYPALISHIRING", 3));
}

TEST(four_rows) {
    CHECK_STR_FREE("PINALSIGYAHRPI", convert("PAYPALISHIRING", 4));
}

TEST(one_row) {
    CHECK_STR_FREE("AB", convert("AB", 1));
}

int main(void) {
    RUN(three_rows);
    RUN(four_rows);
    RUN(one_row);
    return test_failures != 0;
}
