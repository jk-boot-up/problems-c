#include "score_after_operations.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(50, max_k_elements(INTS(10, 10, 10, 10, 10), 5));
    CHECK_INT(17, max_k_elements(INTS(1, 10, 3, 3, 3), 3));
    CHECK_INT(7, max_k_elements(INTS(4), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
