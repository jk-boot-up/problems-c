#include "word_ladder_ii.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[hit hot dot dog cog,hit hot lot log cog]",
                     find_ladders("hit", "cog", STRS("hot", "dot", "dog", "lot", "log", "cog")));
    CHECK_STRVEC_ANY("[]", find_ladders("hit", "cog", STRS("hot", "dot", "dog", "lot", "log")));
    CHECK_STRVEC_ANY("[a c]", find_ladders("a", "c", STRS("a", "b", "c")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
