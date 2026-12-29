#include "sum_of_square_numbers.h"
#include "test.h"

TEST(examples) {
    CHECK(judge_square_sum(5));
    CHECK(!judge_square_sum(3));
    CHECK(judge_square_sum(0));
    CHECK(judge_square_sum(4));
    CHECK(judge_square_sum(2147483600));
    CHECK(!judge_square_sum(2147483647));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
