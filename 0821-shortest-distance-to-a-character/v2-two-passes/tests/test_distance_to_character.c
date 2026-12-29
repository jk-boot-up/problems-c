#include "distance_to_character.h"
#include "test.h"

TEST(examples) {
    int out[12];
    shortest_to_char("loveleetcode", 'e', out);
    CHECK_ARR(out, 12, 3, 2, 1, 0, 1, 0, 0, 1, 2, 2, 1, 0);
    shortest_to_char("aaab", 'b', out);
    CHECK_ARR(out, 4, 3, 2, 1, 0);
    shortest_to_char("bca", 'b', out);
    CHECK_ARR(out, 3, 0, 1, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
