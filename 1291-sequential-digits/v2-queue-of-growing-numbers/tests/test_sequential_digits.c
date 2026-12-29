#include "sequential_digits.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[123,234]", sequential_digits(100, 300));
    CHECK_VEC("[1234,2345,3456,4567,5678,6789,12345]", sequential_digits(1000, 13000));
    CHECK_VEC("[]", sequential_digits(58, 66));
    Vec all = sequential_digits(10, 1000000000);
    CHECK_INT(36, all.len);
    vec_free(&all);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
