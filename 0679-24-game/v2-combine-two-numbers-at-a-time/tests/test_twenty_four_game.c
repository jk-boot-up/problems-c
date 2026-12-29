#include "twenty_four_game.h"
#include "test.h"

TEST(examples) {
    CHECK(judge_point24((int[]){4, 1, 8, 7}));
    CHECK(!judge_point24((int[]){1, 2, 1, 2}));
    CHECK(judge_point24((int[]){3, 3, 8, 8}));
    CHECK(judge_point24((int[]){1, 3, 4, 6}));
    CHECK(!judge_point24((int[]){1, 1, 1, 1}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
