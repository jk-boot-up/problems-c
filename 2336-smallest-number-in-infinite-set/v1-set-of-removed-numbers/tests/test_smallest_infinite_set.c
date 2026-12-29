#include "smallest_infinite_set.h"
#include "test.h"

TEST(example) {
    SmallestInfiniteSet *s = smallest_infinite_set_create();
    smallest_infinite_set_add_back(s, 2);
    for (int i = 1; i <= 3; i++) CHECK_INT(i, smallest_infinite_set_pop_smallest(s));
    smallest_infinite_set_add_back(s, 1);
    smallest_infinite_set_add_back(s, 1);
    CHECK_INT(1, smallest_infinite_set_pop_smallest(s));
    CHECK_INT(4, smallest_infinite_set_pop_smallest(s));
    CHECK_INT(5, smallest_infinite_set_pop_smallest(s));
    smallest_infinite_set_free(s);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
