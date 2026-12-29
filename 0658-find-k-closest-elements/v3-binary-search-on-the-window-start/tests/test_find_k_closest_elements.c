#include "find_k_closest_elements.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[1,2,3,4]", find_closest_elements(INTS(1, 2, 3, 4, 5), 4, 3));
    CHECK_VEC("[1,1,2,3]", find_closest_elements(INTS(1, 1, 2, 3, 4, 5), 4, -1));
    CHECK_VEC("[3,4]", find_closest_elements(INTS(1, 3, 4, 8), 2, 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
