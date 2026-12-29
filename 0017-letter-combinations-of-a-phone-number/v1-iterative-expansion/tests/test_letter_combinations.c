#include "letter_combinations.h"
#include "vec.h"
#include "test.h"

TEST(two_digits) {
    CHECK_STRVEC("[ad,ae,af,bd,be,bf,cd,ce,cf]", letter_combinations("23"));
}

TEST(empty) {
    CHECK_STRVEC("[]", letter_combinations(""));
}

TEST(four_letter_key) {
    CHECK_STRVEC("[p,q,r,s]", letter_combinations("7"));
}

int main(void) {
    RUN(two_digits);
    RUN(empty);
    RUN(four_letter_key);
    return test_failures != 0;
}
