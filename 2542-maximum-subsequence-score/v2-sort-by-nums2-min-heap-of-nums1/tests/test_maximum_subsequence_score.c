#include "maximum_subsequence_score.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(12, max_score((int[]){1, 3, 3, 2}, (int[]){2, 1, 3, 4}, 4, 3));
    CHECK_INT(30, max_score((int[]){4, 2, 3, 1, 1}, (int[]){7, 5, 10, 9, 6}, 5, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
