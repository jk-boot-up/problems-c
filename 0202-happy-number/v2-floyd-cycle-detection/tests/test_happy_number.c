#include "happy_number.h"
#include "test.h"

TEST(checks) {
    CHECK(is_happy(19));
    CHECK(!is_happy(2));
    CHECK(is_happy(1));
    CHECK(is_happy(7));
    CHECK(!is_happy(4));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
