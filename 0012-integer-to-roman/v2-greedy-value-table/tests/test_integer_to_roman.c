#include "integer_to_roman.h"
#include "test.h"

TEST(converts) {
    CHECK_STR_FREE("MMMDCCXLIX", int_to_roman(3749));
    CHECK_STR_FREE("LVIII", int_to_roman(58));
    CHECK_STR_FREE("MCMXCIV", int_to_roman(1994));
    CHECK_STR_FREE("IV", int_to_roman(4));
    CHECK_STR_FREE("MMMCMXCIX", int_to_roman(3999));
    CHECK_STR_FREE("I", int_to_roman(1));
}

int main(void) {
    RUN(converts);
    return test_failures != 0;
}
