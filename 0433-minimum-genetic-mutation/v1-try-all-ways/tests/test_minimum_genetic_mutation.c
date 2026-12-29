#include "minimum_genetic_mutation.h"
#include "test.h"

TEST(one) {
    CHECK_INT(1, min_mutation("AACCGGTT", "AACCGGTA", STRS("AACCGGTA")));
}

TEST(two) {
    CHECK_INT(2, min_mutation("AACCGGTT", "AAACGGTA", STRS("AACCGGTA", "AACCGCTA", "AAACGGTA")));
}

TEST(impossible) {
    CHECK_INT(-1, min_mutation("AAAAAAAA", "CCCCCCCC", STRS("AAAAAAAC", "CCCCCCCC")));
    CHECK_INT(-1, min_mutation("AACCGGTT", "AACCGGTA", NULL, 0));
}

int main(void) {
    RUN(one);
    RUN(two);
    RUN(impossible);
    return test_failures != 0;
}
