#include "asteroid_collision.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[5,10]", asteroid_collision(INTS(5, 10, -5)));
    CHECK_VEC("[]", asteroid_collision(INTS(8, -8)));
    CHECK_VEC("[10]", asteroid_collision(INTS(10, 2, -5)));
    CHECK_VEC("[-2,-1,1,2]", asteroid_collision(INTS(-2, -1, 1, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
