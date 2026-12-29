#include "difference_of_two_arrays.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static Vec2 sorted_rows(Vec2 rows) {
    for (int i = 0; i < rows.len; i++) sort_ints(rows.data[i].data, rows.data[i].len);
    return rows;
}

TEST(examples) {
    CHECK_VEC2("[[1,3],[4,6]]", sorted_rows(find_difference(INTS(1, 2, 3), INTS(2, 4, 6))));
    CHECK_VEC2("[[3],[]]", sorted_rows(find_difference(INTS(1, 2, 3, 3), INTS(1, 1, 2, 2))));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
