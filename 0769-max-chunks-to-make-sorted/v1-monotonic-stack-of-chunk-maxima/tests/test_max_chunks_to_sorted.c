#include "max_chunks_to_sorted.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, max_chunks_to_sorted(INTS(4, 3, 2, 1, 0)));
    CHECK_INT(4, max_chunks_to_sorted(INTS(1, 0, 2, 3, 4)));
    CHECK_INT(2, max_chunks_to_sorted(INTS(2, 0, 1, 4, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
