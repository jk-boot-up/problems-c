#include "perfect_number.h"
#include "test.h"

TEST(examples) {
    CHECK(check_perfect_number(28));
    CHECK(!check_perfect_number(7));
    CHECK(check_perfect_number(6));
    CHECK(!check_perfect_number(1));
    CHECK(check_perfect_number(33550336));
    CHECK(!check_perfect_number(99999999));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
