#include "long_pressed_name.h"
#include "test.h"

TEST(examples) {
    CHECK(is_long_pressed_name("alex", "aaleex"));
    CHECK(!is_long_pressed_name("saeed", "ssaaedd"));
    CHECK(is_long_pressed_name("aab", "aaabb"));
    CHECK(!is_long_pressed_name("alex", "aaleexa"));
    CHECK(!is_long_pressed_name("alexd", "ale"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
