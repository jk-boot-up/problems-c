#include "counting_bits.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[0,1,1]", count_bits(2));
    CHECK_VEC("[0,1,1,2,1,2]", count_bits(5));
    CHECK_VEC("[0]", count_bits(0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
