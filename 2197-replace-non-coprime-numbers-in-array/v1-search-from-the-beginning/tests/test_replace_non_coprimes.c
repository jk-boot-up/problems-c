#include "replace_non_coprimes.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[12,7,6]", replace_non_coprimes(INTS(6, 4, 3, 2, 7, 6, 2)));
    CHECK_VEC("[2,1,1,3]", replace_non_coprimes(INTS(2, 2, 1, 1, 3, 3, 3)));
    CHECK_VEC("[5]", replace_non_coprimes(INTS(5)));
    CHECK_VEC("[60]", replace_non_coprimes(INTS(4, 3, 5, 60)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
