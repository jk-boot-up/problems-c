#include "minimum_height_trees.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static Vec sorted(Vec v) {
    sort_ints(v.data, v.len);
    return v;
}

TEST(examples) {
    CHECK_VEC("[1]", find_min_height_trees(4, (int[][2]){{1, 0}, {1, 2}, {1, 3}}));
    CHECK_VEC("[3,4]", sorted(find_min_height_trees(6, (int[][2]){{3, 0}, {3, 1}, {3, 2}, {3, 4}, {5, 4}})));
    CHECK_VEC("[0]", find_min_height_trees(1, NULL));
    CHECK_VEC("[0,1]", sorted(find_min_height_trees(2, (int[][2]){{0, 1}})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
