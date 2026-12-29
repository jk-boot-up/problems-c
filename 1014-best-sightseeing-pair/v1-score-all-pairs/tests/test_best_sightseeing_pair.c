#include "best_sightseeing_pair.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(11, max_score_sightseeing_pair(INTS(8, 1, 5, 2, 6)));
    CHECK_INT(2, max_score_sightseeing_pair(INTS(1, 2)));
    CHECK_INT(13, max_score_sightseeing_pair(INTS(1, 3, 5, 9, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
