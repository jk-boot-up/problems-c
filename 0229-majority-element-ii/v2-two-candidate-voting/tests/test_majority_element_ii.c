#include "majority_element_ii.h"
#include "util.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[3]", majority_element(INTS(3, 2, 3)));
    CHECK_VEC("[1]", majority_element(INTS(1)));
    Vec both = majority_element(INTS(1, 2));
    sort_ints(both.data, both.len);
    CHECK_VEC("[1,2]", both);
}

TEST(zeros) {
    CHECK_VEC("[0]", majority_element(INTS(0, 0, 0)));
}

int main(void) {
    RUN(examples);
    RUN(zeros);
    return test_failures != 0;
}
