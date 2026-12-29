#include "time_to_inform.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, num_of_minutes(1, 0, (int[]){-1}, (int[]){0}));
    CHECK_INT(1, num_of_minutes(6, 2, (int[]){2, 2, -1, 2, 2, 2}, (int[]){0, 0, 1, 0, 0, 0}));
    CHECK_INT(21, num_of_minutes(7, 6, (int[]){1, 2, 3, 4, 5, 6, -1}, (int[]){0, 6, 5, 4, 3, 2, 1}));
    CHECK_INT(3, num_of_minutes(4, 0, (int[]){-1, 0, 0, 1}, (int[]){1, 2, 5, 0}));
}

TEST(long_chain) {
    enum { N = 100000 };
    static int manager[N], inform[N];
    for (int i = 0; i < N; i++) {
        manager[i] = i - 1;
        inform[i] = 1;
    }
    CHECK_INT(N - 1, num_of_minutes(N, 0, manager, inform));
}

int main(void) {
    RUN(examples);
    RUN(long_chain);
    return test_failures != 0;
}
