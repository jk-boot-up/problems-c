#include "pascals_triangle_ii.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[1,3,3,1]", get_row(3));
    CHECK_VEC("[1]", get_row(0));
    CHECK_VEC("[1,1]", get_row(1));
    Vec row = get_row(33);
    CHECK_INT(1166803110, row.data[16]);
    vec_free(&row);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
