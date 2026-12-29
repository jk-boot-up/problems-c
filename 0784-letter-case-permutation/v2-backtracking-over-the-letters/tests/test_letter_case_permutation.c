#include "letter_case_permutation.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[A1B2,A1b2,a1B2,a1b2]", letter_case_permutation("a1b2"));
    CHECK_STRVEC_ANY("[3Z4,3z4]", letter_case_permutation("3z4"));
    CHECK_STRVEC_ANY("[12]", letter_case_permutation("12"));
    CHECK_STRVEC_ANY("[C,c]", letter_case_permutation("C"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
