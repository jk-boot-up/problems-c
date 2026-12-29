#include "unique_paths.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(28, unique_paths(3, 7));
    CHECK_INT(3, unique_paths(3, 2));
    CHECK_INT(1, unique_paths(1, 1));
    CHECK_INT(48620, unique_paths(10, 10));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
