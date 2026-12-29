#include "course_schedule_ii.h"
#include "vec.h"
#include "test.h"

TEST(diamond) {
    int pre[][2] = {{1, 0}, {2, 0}, {3, 1}, {3, 2}}, pos[4] = {0};
    Vec order = find_order(4, pre, 4);
    CHECK_INT(4, order.len);
    for (int i = 0; i < order.len; i++) pos[order.data[i]] = i;
    for (int i = 0; i < 4; i++) CHECK(pos[pre[i][1]] < pos[pre[i][0]]);
    vec_free(&order);
}

TEST(cycle) {
    CHECK_VEC("[]", find_order(2, ROWS(2, {1, 0}, {0, 1})));
}

TEST(single) {
    CHECK_VEC("[0]", find_order(1, NULL, 0));
}

int main(void) {
    RUN(diamond);
    RUN(cycle);
    RUN(single);
    return test_failures != 0;
}
