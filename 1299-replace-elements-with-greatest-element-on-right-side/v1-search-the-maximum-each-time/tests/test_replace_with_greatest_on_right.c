#include "replace_with_greatest_on_right.h"
#include "test.h"

TEST(examples) {
    int one[] = {17, 18, 5, 4, 6, 1}, two[] = {400};
    replace_elements(one, 6);
    CHECK_ARR(one, 6, 18, 6, 6, 6, 1, -1);
    replace_elements(two, 1);
    CHECK_ARR(two, 1, -1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
