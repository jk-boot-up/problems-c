#include "triangle.h"
#include "test.h"

TEST(example) {
    int *triangle[] = {(int[]){2}, (int[]){3, 4}, (int[]){6, 5, 7}, (int[]){4, 1, 8, 3}};
    CHECK_INT(11, minimum_total(triangle, 4));
}

TEST(single) {
    int *triangle[] = {(int[]){-10}};
    CHECK_INT(-10, minimum_total(triangle, 1));
}

int main(void) {
    RUN(example);
    RUN(single);
    return test_failures != 0;
}
