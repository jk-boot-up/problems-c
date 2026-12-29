#include "majority_element.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(3, majority_element(INTS(3, 2, 3)));
}

TEST(example2) {
    CHECK_INT(2, majority_element(INTS(2, 2, 1, 1, 1, 2, 2)));
}

TEST(single) {
    CHECK_INT(-7, majority_element(INTS(-7)));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(single);
    return test_failures != 0;
}
