#include "bulls_and_cows.h"
#include "test.h"

TEST(hints) {
    CHECK_STR_FREE("1A3B", get_hint("1807", "7810"));
    CHECK_STR_FREE("1A1B", get_hint("1123", "0111"));
    CHECK_STR_FREE("0A0B", get_hint("1", "0"));
    CHECK_STR_FREE("1A0B", get_hint("1", "1"));
    CHECK_STR_FREE("0A4B", get_hint("1122", "2211"));
    CHECK_STR_FREE("3A0B", get_hint("1122", "1222"));
}

int main(void) {
    RUN(hints);
    return test_failures != 0;
}
