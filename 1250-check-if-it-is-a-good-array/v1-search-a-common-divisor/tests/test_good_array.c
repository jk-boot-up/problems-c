#include "good_array.h"
#include "test.h"

TEST(examples) {
    CHECK(is_good_array(INTS(12, 5, 7, 23)));
    CHECK(is_good_array(INTS(29, 6, 10)));
    CHECK(!is_good_array(INTS(3, 6)));
    CHECK(is_good_array(INTS(1)));
    CHECK(is_good_array(INTS(6, 10, 15)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
