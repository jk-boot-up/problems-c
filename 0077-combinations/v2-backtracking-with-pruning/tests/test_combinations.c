#include "combinations.h"
#include "vec.h"
#include "test.h"

TEST(four_choose_two) {
    CHECK_VEC2("[[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]", combine(4, 2));
}

TEST(choose_all) {
    CHECK_VEC2("[[1,2,3]]", combine(3, 3));
}

TEST(count) {
    Vec2 out = combine(20, 10);
    CHECK_INT(184756, out.len);
    vec2_free(&out);
}

int main(void) {
    RUN(four_choose_two);
    RUN(choose_all);
    RUN(count);
    return test_failures != 0;
}
