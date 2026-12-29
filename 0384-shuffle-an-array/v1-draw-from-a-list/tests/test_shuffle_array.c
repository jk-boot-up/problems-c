#include "shuffle_array.h"
#include "util.h"
#include "test.h"

TEST(reset_and_permutation) {
    Shuffler *s = shuffler_create(INTS(1, 2, 3, 4, 5));
    int out[5];
    shuffler_shuffle(s, out);
    sort_ints(out, 5);
    CHECK_ARR(out, 5, 1, 2, 3, 4, 5);
    shuffler_reset(s, out);
    CHECK_ARR(out, 5, 1, 2, 3, 4, 5);
    shuffler_free(s);
}

TEST(all_permutations_are_equally_likely) {
    srand(1);
    Shuffler *s = shuffler_create(INTS(1, 2, 3));
    int seen[400] = {0}, out[3], found = 0;
    for (int i = 0; i < 60000; i++) {
        shuffler_shuffle(s, out);
        seen[100 * out[0] + 10 * out[1] + out[2]]++;
    }
    for (int i = 0; i < 400; i++) {
        if (seen[i] == 0) continue;
        found++;
        CHECK(abs(seen[i] - 10000) < 600);
    }
    CHECK_INT(6, found);
    shuffler_free(s);
}

int main(void) {
    RUN(reset_and_permutation);
    RUN(all_permutations_are_equally_likely);
    return test_failures != 0;
}
