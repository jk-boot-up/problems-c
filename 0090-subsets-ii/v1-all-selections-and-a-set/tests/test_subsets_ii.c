#include "subsets_ii.h"
#include "vec.h"
#include "test.h"

TEST(duplicates) {
    CHECK_VEC2("[[],[1],[1,2],[1,2,2],[2],[2,2]]", subsets_with_dup(INTS(1, 2, 2)));
}

TEST(single) {
    CHECK_VEC2("[[],[0]]", subsets_with_dup(INTS(0)));
}

int main(void) {
    RUN(duplicates);
    RUN(single);
    return test_failures != 0;
}
