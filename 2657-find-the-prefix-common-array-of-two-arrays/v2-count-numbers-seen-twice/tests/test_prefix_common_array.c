#include "prefix_common_array.h"
#include "test.h"

TEST(examples) {
    int out[4];
    find_the_prefix_common_array((int[]){1, 3, 2, 4}, (int[]){3, 1, 2, 4}, 4, out);
    CHECK_ARR(out, 4, 0, 2, 3, 4);
    find_the_prefix_common_array((int[]){2, 3, 1}, (int[]){3, 1, 2}, 3, out);
    CHECK_ARR(out, 3, 0, 1, 3);
    find_the_prefix_common_array((int[]){1}, (int[]){1}, 1, out);
    CHECK_ARR(out, 1, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
