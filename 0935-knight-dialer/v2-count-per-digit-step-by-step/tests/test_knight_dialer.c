#include "knight_dialer.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, knight_dialer(1));
    CHECK_INT(20, knight_dialer(2));
    CHECK_INT(46, knight_dialer(3));
    CHECK_INT(104, knight_dialer(4));
    CHECK_INT(136006598, knight_dialer(3131));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
