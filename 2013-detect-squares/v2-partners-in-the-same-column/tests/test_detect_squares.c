#include "detect_squares.h"
#include "test.h"

#define P(x, y) (const int[]){x, y}

TEST(examples) {
    DetectSquares *d = detect_squares_create();
    CHECK_INT(0, detect_squares_count(d, P(0, 0)));
    detect_squares_add(d, P(3, 10));
    detect_squares_add(d, P(11, 2));
    detect_squares_add(d, P(3, 2));
    CHECK_INT(1, detect_squares_count(d, P(11, 10)));
    CHECK_INT(0, detect_squares_count(d, P(14, 8)));
    detect_squares_add(d, P(11, 2));
    CHECK_INT(2, detect_squares_count(d, P(11, 10)));
    detect_squares_add(d, P(19, 2));
    detect_squares_add(d, P(19, 10));
    CHECK_INT(4, detect_squares_count(d, P(11, 10)));
    detect_squares_free(d);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
