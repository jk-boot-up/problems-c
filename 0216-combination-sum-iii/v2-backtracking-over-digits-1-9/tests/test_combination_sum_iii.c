#include "combination_sum_iii.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC2("[[1,2,4]]", combination_sum3(3, 7));
    CHECK_VEC2("[[1,2,6],[1,3,5],[2,3,4]]", combination_sum3(3, 9));
    CHECK_VEC2("[]", combination_sum3(4, 1));
    CHECK_VEC2("[[1,2,3,4,5,6,7,8,9]]", combination_sum3(9, 45));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
