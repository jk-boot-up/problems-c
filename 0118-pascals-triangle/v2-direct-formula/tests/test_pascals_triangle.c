#include "pascals_triangle.h"
#include "vec.h"
#include "test.h"

TEST(five) {
    CHECK_VEC2("[[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]", generate(5));
}

TEST(one) {
    CHECK_VEC2("[[1]]", generate(1));
}

int main(void) {
    RUN(five);
    RUN(one);
    return test_failures != 0;
}
