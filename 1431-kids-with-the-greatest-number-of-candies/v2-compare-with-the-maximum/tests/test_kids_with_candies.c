#include "kids_with_candies.h"
#include "test.h"

TEST(examples) {
    bool out[5], first[] = {true, true, true, false, true}, second[] = {true, false, false, false, false};
    kids_with_candies(INTS(2, 3, 5, 1, 3), 3, out);
    for (int i = 0; i < 5; i++) CHECK_INT(first[i], out[i]);
    kids_with_candies(INTS(4, 2, 1, 1, 2), 1, out);
    for (int i = 0; i < 5; i++) CHECK_INT(second[i], out[i]);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
