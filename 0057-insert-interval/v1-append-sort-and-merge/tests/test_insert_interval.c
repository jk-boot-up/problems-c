#include "insert_interval.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_VEC2("[[1,5],[6,9]]", insert(ROWS(2, {1, 3}, {6, 9}), 2, 5));
}

TEST(merges_several) {
    CHECK_VEC2("[[1,2],[3,10],[12,16]]", insert(ROWS(2, {1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}), 4, 8));
}

TEST(into_empty) {
    CHECK_VEC2("[[5,7]]", insert(NULL, 0, 5, 7));
}

int main(void) {
    RUN(example1);
    RUN(merges_several);
    RUN(into_empty);
    return test_failures != 0;
}
