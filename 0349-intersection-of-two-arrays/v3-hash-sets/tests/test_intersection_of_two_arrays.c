#include "intersection_of_two_arrays.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static Vec sorted(Vec v) {
    sort_ints(v.data, v.len);
    return v;
}

TEST(examples) {
    CHECK_VEC("[2]", intersection(INTS(1, 2, 2, 1), INTS(2, 2)));
    CHECK_VEC("[4,9]", sorted(intersection(INTS(4, 9, 5), INTS(9, 4, 9, 8, 4))));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
