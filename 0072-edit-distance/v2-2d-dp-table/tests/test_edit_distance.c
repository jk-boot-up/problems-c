#include "edit_distance.h"
#include "test.h"

TEST(distances) {
    CHECK_INT(3, min_distance("horse", "ros"));
    CHECK_INT(5, min_distance("intention", "execution"));
    CHECK_INT(3, min_distance("", "abc"));
    CHECK_INT(0, min_distance("abc", "abc"));
    CHECK_INT(3, min_distance("kitten", "sitting"));
}

int main(void) {
    RUN(distances);
    return test_failures != 0;
}
