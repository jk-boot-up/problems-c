#include "permutations.h"
#include "vec.h"
#include "test.h"

TEST(three) {
    CHECK_VEC2_ANY("[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]", permute(INTS(1, 2, 3)));
}

TEST(count) {
    Vec2 out = permute(INTS(1, 2, 3, 4, 5, 6));
    CHECK_INT(720, out.len);
    vec2_free(&out);
}

TEST(single) {
    CHECK_VEC2("[[1]]", permute(INTS(1)));
}

int main(void) {
    RUN(three);
    RUN(count);
    RUN(single);
    return test_failures != 0;
}
