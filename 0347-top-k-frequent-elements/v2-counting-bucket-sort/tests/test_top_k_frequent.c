#include "top_k_frequent.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static Vec sorted(Vec v) {
    sort_ints(v.data, v.len);
    return v;
}

TEST(examples) {
    CHECK_VEC("[1,2]", sorted(top_k_frequent(INTS(1, 1, 1, 2, 2, 3), 2)));
    CHECK_VEC("[1]", sorted(top_k_frequent(INTS(1), 1)));
}

TEST(negatives) {
    CHECK_VEC("[-1,2]", sorted(top_k_frequent(INTS(4, -1, -1, 2, -1, 2, 3), 2)));
}

int main(void) {
    RUN(examples);
    RUN(negatives);
    return test_failures != 0;
}
