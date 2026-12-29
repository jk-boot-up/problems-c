#include "count_good_strings.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, count_good_strings(3, 3, 1, 1));
    CHECK_INT(5, count_good_strings(2, 3, 1, 2));
    CHECK_INT(1, count_good_strings(4, 5, 4, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
