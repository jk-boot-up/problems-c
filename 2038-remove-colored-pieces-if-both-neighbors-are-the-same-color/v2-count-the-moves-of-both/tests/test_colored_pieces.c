#include "colored_pieces.h"
#include "test.h"

TEST(examples) {
    CHECK(winner_of_game("AAABABB"));
    CHECK(!winner_of_game("AA"));
    CHECK(!winner_of_game("ABBBBBBBAAA"));
    CHECK(!winner_of_game("AAABBB"));
    CHECK(winner_of_game("AAAAABBB"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
