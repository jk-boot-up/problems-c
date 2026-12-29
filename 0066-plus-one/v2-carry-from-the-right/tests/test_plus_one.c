#include "plus_one.h"
#include "vec.h"
#include "test.h"

TEST(simple) {
    CHECK_VEC("[1,2,4]", plus_one(INTS(1, 2, 3)));
}

TEST(carry) {
    CHECK_VEC("[1,3,0,0]", plus_one(INTS(1, 2, 9, 9)));
}

TEST(all_nines) {
    CHECK_VEC("[1,0,0]", plus_one(INTS(9, 9)));
}

TEST(longer_than_any_integer) {
    int digits[100];
    for (int i = 0; i < 100; i++) digits[i] = 9;
    Vec out = plus_one(digits, 100);
    CHECK_INT(101, out.len);
    for (int i = 0; i < out.len; i++) CHECK_INT(i == 0, out.data[i]);
    vec_free(&out);
}

int main(void) {
    RUN(simple);
    RUN(carry);
    RUN(all_nines);
    RUN(longer_than_any_integer);
    return test_failures != 0;
}
