#include "max_chunks_sorted.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, max_chunks_to_sorted(INTS(5, 4, 3, 2, 1)));
    CHECK_INT(4, max_chunks_to_sorted(INTS(2, 1, 3, 4, 4)));
    CHECK_INT(1, max_chunks_to_sorted(INTS(7)));
    CHECK_INT(3, max_chunks_to_sorted(INTS(1, 4, 2, 3, 6, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
