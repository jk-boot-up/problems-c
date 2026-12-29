#include "word_ladder.h"
#include "test.h"

TEST(reachable) {
    CHECK_INT(5, ladder_length("hit", "cog", STRS("hot", "dot", "dog", "lot", "log", "cog")));
}

TEST(end_missing) {
    CHECK_INT(0, ladder_length("hit", "cog", STRS("hot", "dot", "dog", "lot", "log")));
}

TEST(one_step) {
    CHECK_INT(2, ladder_length("a", "c", STRS("a", "b", "c")));
}

int main(void) {
    RUN(reachable);
    RUN(end_missing);
    RUN(one_step);
    return test_failures != 0;
}
