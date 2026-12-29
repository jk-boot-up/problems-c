#include "max_frequency_elements.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_frequency_elements(INTS(1, 2, 2, 3, 1, 4)));
    CHECK_INT(5, max_frequency_elements(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(3, max_frequency_elements(INTS(7, 7, 7, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
