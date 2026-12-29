#include "permutations_ii.h"
#include "vec.h"
#include "test.h"

TEST(duplicates) {
    CHECK_VEC2("[[1,1,2],[1,2,1],[2,1,1]]", permute_unique(INTS(1, 1, 2)));
}

TEST(distinct) {
    Vec2 out = permute_unique(INTS(1, 2, 3));
    CHECK_INT(6, out.len);
    vec2_free(&out);
}

int main(void) {
    RUN(duplicates);
    RUN(distinct);
    return test_failures != 0;
}
