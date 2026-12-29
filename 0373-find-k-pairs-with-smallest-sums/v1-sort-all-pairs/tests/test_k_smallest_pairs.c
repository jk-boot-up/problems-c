#include "k_smallest_pairs.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_VEC2("[[1,2],[1,4],[1,6]]", k_smallest_pairs(INTS(1, 7, 11), INTS(2, 4, 6), 3));
}

TEST(sums_only) {
    Vec2 out = k_smallest_pairs(INTS(1, 1, 2), INTS(1, 2, 3), 2);
    CHECK_INT(2, out.len);
    for (int i = 0; i < out.len; i++) CHECK_INT(2, out.data[i].data[0] + out.data[i].data[1]);
    vec2_free(&out);
}

TEST(all_pairs) {
    Vec2 out = k_smallest_pairs(INTS(1, 2), INTS(3, 4), 4);
    CHECK_INT(4, out.len);
    vec2_free(&out);
}

int main(void) {
    RUN(example1);
    RUN(sums_only);
    RUN(all_pairs);
    return test_failures != 0;
}
