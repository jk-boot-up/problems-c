#include "combination_sum.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_VEC2("[[2,2,3],[7]]", combination_sum(INTS(2, 3, 6, 7), 7));
}

TEST(example2) {
    CHECK_VEC2("[[2,2,2,2],[2,3,3],[3,5]]", combination_sum(INTS(2, 3, 5), 8));
}

TEST(none) {
    CHECK_VEC2("[]", combination_sum(INTS(2), 1));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(none);
    return test_failures != 0;
}
