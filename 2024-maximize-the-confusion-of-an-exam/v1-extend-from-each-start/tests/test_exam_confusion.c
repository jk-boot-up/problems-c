#include "exam_confusion.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_consecutive_answers("TTFF", 2));
    CHECK_INT(3, max_consecutive_answers("TFFT", 1));
    CHECK_INT(5, max_consecutive_answers("TTFTTFTT", 1));
    CHECK_INT(1, max_consecutive_answers("F", 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
