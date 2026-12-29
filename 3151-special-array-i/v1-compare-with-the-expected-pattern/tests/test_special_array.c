#include "special_array.h"
#include "test.h"

TEST(examples) {
    CHECK(is_array_special(INTS(1)));
    CHECK(is_array_special(INTS(2, 1, 4)));
    CHECK(!is_array_special(INTS(4, 3, 1, 6)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
