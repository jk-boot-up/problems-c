#include "contains_duplicate.h"
#include "test.h"

TEST(examples) {
    CHECK(contains_duplicate(INTS(1, 2, 3, 1)));
    CHECK(!contains_duplicate(INTS(1, 2, 3, 4)));
    CHECK(contains_duplicate(INTS(1, 1, 1, 3, 3, 4, 3, 2, 4, 2)));
}

TEST(single) {
    CHECK(!contains_duplicate(INTS(7)));
}

int main(void) {
    RUN(examples);
    RUN(single);
    return test_failures != 0;
}
