#include "max_team_performance.h"
#include "test.h"

TEST(examples) {
    int speed[] = {2, 10, 3, 1, 5, 8}, efficiency[] = {5, 4, 3, 9, 7, 2};
    CHECK_INT(60, max_performance(6, speed, efficiency, 2));
    CHECK_INT(68, max_performance(6, speed, efficiency, 3));
    CHECK_INT(72, max_performance(6, speed, efficiency, 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
