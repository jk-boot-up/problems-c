#include "increasing_triplet.h"
#include "test.h"

TEST(examples) {
    CHECK(increasing_triplet(INTS(1, 2, 3, 4, 5)));
    CHECK(!increasing_triplet(INTS(5, 4, 3, 2, 1)));
    CHECK(increasing_triplet(INTS(2, 1, 5, 0, 4, 6)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
