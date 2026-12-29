#include "same_differences.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[181,292,707,818,929]", nums_same_consec_diff(3, 7));
    CHECK_VEC("[10,12,21,23,32,34,43,45,54,56,65,67,76,78,87,89,98]", nums_same_consec_diff(2, 1));
    CHECK_VEC("[11,22,33,44,55,66,77,88,99]", nums_same_consec_diff(2, 0));
    CHECK_VEC("[90]", nums_same_consec_diff(2, 9));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
