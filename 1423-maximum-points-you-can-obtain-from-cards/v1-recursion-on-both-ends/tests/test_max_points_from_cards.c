#include "max_points_from_cards.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(12, max_score(INTS(1, 2, 3, 4, 5, 6, 1), 3));
    CHECK_INT(4, max_score(INTS(2, 2, 2), 2));
    CHECK_INT(55, max_score(INTS(9, 7, 7, 9, 7, 7, 9), 7));
    CHECK_INT(202, max_score(INTS(1, 79, 80, 1, 1, 1, 200, 1), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
