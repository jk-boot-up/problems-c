#include "job_scheduling.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(120, job_scheduling((int[]){1, 2, 3, 3}, (int[]){3, 4, 5, 6}, (int[]){50, 10, 40, 70}, 4));
    CHECK_INT(150, job_scheduling((int[]){1, 2, 3, 4, 6}, (int[]){3, 5, 10, 6, 9}, (int[]){20, 20, 100, 70, 60}, 5));
    CHECK_INT(6, job_scheduling((int[]){1, 1, 1}, (int[]){2, 3, 4}, (int[]){5, 6, 4}, 3));
    CHECK_INT(7, job_scheduling((int[]){1}, (int[]){9}, (int[]){7}, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
