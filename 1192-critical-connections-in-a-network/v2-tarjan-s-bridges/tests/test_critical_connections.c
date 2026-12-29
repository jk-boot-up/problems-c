#include "critical_connections.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static Vec2 sorted_pairs(Vec2 pairs) {
    for (int i = 0; i < pairs.len; i++) sort_ints(pairs.data[i].data, 2);
    return pairs;
}

TEST(examples) {
    CHECK_VEC2("[[1,3]]", sorted_pairs(critical_connections(4, ROWS(2, {0, 1}, {1, 2}, {2, 0}, {1, 3}))));
    CHECK_VEC2("[[0,1]]", sorted_pairs(critical_connections(2, ROWS(2, {0, 1}))));
    CHECK_VEC2("[]", critical_connections(3, ROWS(2, {0, 1}, {1, 2}, {2, 0})));
    CHECK_VEC2("[[2,3]]", sorted_pairs(critical_connections(6, ROWS(2, {0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}))));
    CHECK_VEC2_ANY("[[0,1],[1,2]]", sorted_pairs(critical_connections(3, ROWS(2, {0, 1}, {1, 2}))));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
