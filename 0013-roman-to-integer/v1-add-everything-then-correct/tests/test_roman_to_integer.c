#include "roman_to_integer.h"
#include "test.h"

TEST(converts) {
    CHECK_INT(3, roman_to_int("III"));
    CHECK_INT(58, roman_to_int("LVIII"));
    CHECK_INT(1994, roman_to_int("MCMXCIV"));
    CHECK_INT(4, roman_to_int("IV"));
    CHECK_INT(3999, roman_to_int("MMMCMXCIX"));
}

int main(void) {
    RUN(converts);
    return test_failures != 0;
}
