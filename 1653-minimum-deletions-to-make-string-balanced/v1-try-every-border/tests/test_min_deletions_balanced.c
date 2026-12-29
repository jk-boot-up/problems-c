#include "min_deletions_balanced.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, minimum_deletions("aababbab"));
    CHECK_INT(2, minimum_deletions("bbaaaaabb"));
    CHECK_INT(0, minimum_deletions("aabb"));
    CHECK_INT(1, minimum_deletions("ba"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
