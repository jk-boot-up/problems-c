#include "find_all_duplicates.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[2,3]", find_duplicates(INTS(4, 3, 2, 7, 8, 2, 3, 1)));
    CHECK_VEC("[1]", find_duplicates(INTS(1, 1, 2)));
    CHECK_VEC("[]", find_duplicates(INTS(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
