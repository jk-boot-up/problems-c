#include "can_i_win.h"
#include "test.h"

TEST(examples) {
    CHECK(!can_i_win(10, 11));
    CHECK(can_i_win(10, 0));
    CHECK(can_i_win(10, 1));
    CHECK(!can_i_win(4, 11));
    CHECK(can_i_win(4, 6));
    CHECK(!can_i_win(5, 16));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
