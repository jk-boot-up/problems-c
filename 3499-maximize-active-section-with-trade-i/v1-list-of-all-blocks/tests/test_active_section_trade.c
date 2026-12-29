#include "active_section_trade.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, max_active_sections_after_trade("01"));
    CHECK_INT(4, max_active_sections_after_trade("0100"));
    CHECK_INT(7, max_active_sections_after_trade("1000100"));
    CHECK_INT(4, max_active_sections_after_trade("01010"));
    CHECK_INT(0, max_active_sections_after_trade("000"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
