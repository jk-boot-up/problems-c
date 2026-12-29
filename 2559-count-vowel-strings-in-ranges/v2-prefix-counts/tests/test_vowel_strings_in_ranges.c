#include "vowel_strings_in_ranges.h"
#include "test.h"

TEST(examples) {
    int answer[3];
    vowel_strings(STRS("aba", "bcb", "ece", "aa", "e"), ROWS(2, {0, 2}, {1, 4}, {1, 1}), answer);
    CHECK_ARR(answer, 3, 2, 3, 0);
    vowel_strings(STRS("a", "e", "i"), ROWS(2, {0, 2}, {0, 1}, {2, 2}), answer);
    CHECK_ARR(answer, 3, 3, 2, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
