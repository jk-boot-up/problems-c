#include "balanced_number.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(22, next_beautiful_number(1));
    CHECK_INT(1333, next_beautiful_number(1000));
    CHECK_INT(3133, next_beautiful_number(3000));
    CHECK_INT(1, next_beautiful_number(0));
    CHECK_INT(1224444, next_beautiful_number(1000000));
    CHECK_INT(122, next_beautiful_number(22));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
