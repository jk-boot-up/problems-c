#include "maximum69_number.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(9969, maximum69_number(9669));
    CHECK_INT(9999, maximum69_number(9996));
    CHECK_INT(9999, maximum69_number(9999));
    CHECK_INT(9, maximum69_number(6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
