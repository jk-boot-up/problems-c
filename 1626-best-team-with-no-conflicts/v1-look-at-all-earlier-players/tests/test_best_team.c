#include "best_team.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(34, best_team_score((int[]){1, 3, 5, 10, 15}, INTS(1, 2, 3, 4, 5)));
    CHECK_INT(16, best_team_score((int[]){4, 5, 6, 5}, INTS(2, 1, 2, 1)));
    CHECK_INT(6, best_team_score((int[]){1, 2, 3, 5}, INTS(8, 9, 10, 1)));
    CHECK_INT(20, best_team_score((int[]){5, 5, 5, 5}, INTS(3, 1, 2, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
