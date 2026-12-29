#include "nearest_exit.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, nearest_exit(CGRID(4, "++.+", "...+", "+++."), (int[]){1, 2}));
    CHECK_INT(2, nearest_exit(CGRID(3, "+++", "...", "+++"), (int[]){1, 0}));
    CHECK_INT(-1, nearest_exit(CGRID(2, ".+"), (int[]){0, 0}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
