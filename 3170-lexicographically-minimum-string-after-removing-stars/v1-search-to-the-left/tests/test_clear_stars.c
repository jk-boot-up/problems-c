#include "clear_stars.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("aab", clear_stars("aaba*"));
    CHECK_STR_FREE("abc", clear_stars("abc"));
    CHECK_STR_FREE("", clear_stars("de**"));
    CHECK_STR_FREE("bcd", clear_stars("bacda**"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
