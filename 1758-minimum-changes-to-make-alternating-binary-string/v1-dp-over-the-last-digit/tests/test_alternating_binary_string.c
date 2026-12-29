#include "alternating_binary_string.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_operations("0100"));
    CHECK_INT(0, min_operations("10"));
    CHECK_INT(2, min_operations("1111"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
