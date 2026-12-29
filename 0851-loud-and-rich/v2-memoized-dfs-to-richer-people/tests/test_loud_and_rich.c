#include "loud_and_rich.h"
#include "test.h"

TEST(examples) {
    int answer[8];
    loud_and_rich(ROWS(2, {1, 0}, {2, 1}, {3, 1}, {3, 7}, {4, 3}, {5, 3}, {6, 3}), INTS(3, 2, 5, 4, 6, 1, 7, 0), answer);
    CHECK_ARR(answer, 8, 5, 5, 2, 5, 4, 5, 6, 7);
    loud_and_rich(NULL, 0, INTS(0), answer);
    CHECK_ARR(answer, 1, 0);
    loud_and_rich(ROWS(2, {0, 1}, {1, 2}), INTS(0, 1, 2), answer);
    CHECK_ARR(answer, 3, 0, 0, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
