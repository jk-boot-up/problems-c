#include "valid_square.h"
#include "test.h"

#define P(x, y) (const int[]){x, y}

TEST(examples) {
    CHECK(valid_square(P(0, 0), P(1, 1), P(1, 0), P(0, 1)));
    CHECK(!valid_square(P(0, 0), P(1, 1), P(1, 0), P(0, 12)));
    CHECK(valid_square(P(1, 0), P(-1, 0), P(0, 1), P(0, -1)));
    CHECK(!valid_square(P(0, 0), P(0, 0), P(0, 0), P(0, 0)));
    CHECK(!valid_square(P(0, 0), P(2, 1), P(4, 0), P(2, -1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
