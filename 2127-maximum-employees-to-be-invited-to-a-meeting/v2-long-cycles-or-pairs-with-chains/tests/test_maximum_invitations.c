#include "maximum_invitations.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, maximum_invitations(INTS(2, 2, 1, 2)));
    CHECK_INT(3, maximum_invitations(INTS(1, 2, 0)));
    CHECK_INT(4, maximum_invitations(INTS(3, 0, 1, 4, 1)));
    CHECK_INT(6, maximum_invitations(INTS(1, 0, 0, 2, 1, 4, 7, 8, 9, 6, 7, 10, 8)));
    CHECK_INT(4, maximum_invitations(INTS(1, 0, 3, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
