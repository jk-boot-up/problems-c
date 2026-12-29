#include "unique_occurrences.h"
#include "test.h"

TEST(examples) {
    CHECK(unique_occurrences(INTS(1, 2, 2, 1, 1, 3)));
    CHECK(!unique_occurrences(INTS(1, 2)));
    CHECK(unique_occurrences(INTS(-3, 0, 1, -3, 1, 1, 1, -3, 10, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
