#include "find_disappeared_numbers.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[5,6]", find_disappeared_numbers(INTS(4, 3, 2, 7, 8, 2, 3, 1)));
    CHECK_VEC("[2]", find_disappeared_numbers(INTS(1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
