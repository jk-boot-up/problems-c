#include "three_digit_even.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[102,120,130,132,210,230,302,310,312,320]", find_even_numbers(INTS(2, 1, 3, 0)));
    CHECK_VEC("[222,228,282,288,822,828,882]", find_even_numbers(INTS(2, 2, 8, 8, 2)));
    CHECK_VEC("[]", find_even_numbers(INTS(3, 7, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
