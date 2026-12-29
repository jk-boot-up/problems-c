#include "visible_people_in_queue.h"
#include "test.h"

TEST(examples) {
    int out[6];
    can_see_persons_count(INTS(10, 6, 8, 5, 11, 9), out);
    CHECK_ARR(out, 6, 3, 1, 2, 1, 1, 0);
    can_see_persons_count(INTS(5, 1, 2, 3, 10), out);
    CHECK_ARR(out, 5, 4, 1, 1, 1, 0);
    can_see_persons_count(INTS(4), out);
    CHECK_ARR(out, 1, 0);
    can_see_persons_count(INTS(3, 2, 1), out);
    CHECK_ARR(out, 3, 1, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
