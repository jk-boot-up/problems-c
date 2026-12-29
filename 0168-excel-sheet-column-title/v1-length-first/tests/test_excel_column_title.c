#include "excel_column_title.h"
#include "test.h"

TEST(titles) {
    int columns[] = {1, 26, 27, 28, 52, 701, 702, 703, INT_MAX};
    const char *names[] = {"A", "Z", "AA", "AB", "AZ", "ZY", "ZZ", "AAA", "FXSHRXW"};
    for (int i = 0; i < 9; i++) CHECK_STR_FREE(names[i], convert_to_title(columns[i]));
}

int main(void) {
    RUN(titles);
    return test_failures != 0;
}
