#include "add_to_array_form.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[1,2,3,4]", add_to_array_form(INTS(1, 2, 0, 0), 34));
    CHECK_VEC("[4,5,5]", add_to_array_form(INTS(2, 7, 4), 181));
    CHECK_VEC("[1,0,2,1]", add_to_array_form(INTS(2, 1, 5), 806));
    CHECK_VEC("[1,0,0,0,0]", add_to_array_form(INTS(0), 10000));
    CHECK_VEC("[1,0,0,0,0,0,0,0,0,0,2]", add_to_array_form(INTS(9, 9, 9, 9, 9, 9, 9, 9, 9, 9), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
