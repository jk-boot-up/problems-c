#include "smallest_letter_greater_than_target.h"
#include "test.h"

TEST(examples) {
    CHECK_INT('c', next_greatest_letter("cfj", 'a'));
    CHECK_INT('f', next_greatest_letter("cfj", 'c'));
    CHECK_INT('x', next_greatest_letter("xxyy", 'z'));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
