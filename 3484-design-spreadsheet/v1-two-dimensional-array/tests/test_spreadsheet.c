#include "spreadsheet.h"
#include "test.h"

TEST(examples) {
    Spreadsheet *s = spreadsheet_create(3);
    CHECK_INT(12, spreadsheet_get_value(s, "=5+7"));
    spreadsheet_set_cell(s, "A1", 10);
    CHECK_INT(16, spreadsheet_get_value(s, "=A1+6"));
    spreadsheet_set_cell(s, "B2", 15);
    CHECK_INT(25, spreadsheet_get_value(s, "=A1+B2"));
    spreadsheet_reset_cell(s, "A1");
    CHECK_INT(15, spreadsheet_get_value(s, "=A1+B2"));
    CHECK_INT(0, spreadsheet_get_value(s, "=C3+Z1"));
    spreadsheet_free(s);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
