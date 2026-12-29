#include "shuffle_the_array.h"
#include "test.h"

TEST(examples) {
    int one[] = {2, 5, 1, 3, 4, 7}, two[] = {1, 2, 3, 4, 4, 3, 2, 1}, three[] = {1, 2};
    shuffle(one, 3);
    CHECK_ARR(one, 6, 2, 3, 5, 4, 1, 7);
    shuffle(two, 4);
    CHECK_ARR(two, 8, 1, 4, 2, 3, 3, 2, 4, 1);
    shuffle(three, 1);
    CHECK_ARR(three, 2, 1, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
