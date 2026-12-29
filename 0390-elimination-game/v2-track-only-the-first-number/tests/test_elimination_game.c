#include "elimination_game.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, last_remaining(9));
    CHECK_INT(1, last_remaining(1));
    CHECK_INT(8, last_remaining(10));
    CHECK_INT(54, last_remaining(100));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
