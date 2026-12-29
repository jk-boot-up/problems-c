#include "predict_the_winner.h"
#include "test.h"

TEST(examples) {
    CHECK(!predict_the_winner(INTS(1, 5, 2)));
    CHECK(predict_the_winner(INTS(1, 5, 233, 7)));
    CHECK(predict_the_winner(INTS(0)));
    CHECK(predict_the_winner(INTS(2, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
