#include "to_hex.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("1a", to_hex(26));
    CHECK_STR_FREE("ffffffff", to_hex(-1));
    CHECK_STR_FREE("0", to_hex(0));
    CHECK_STR_FREE("80000000", to_hex(INT_MIN));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
