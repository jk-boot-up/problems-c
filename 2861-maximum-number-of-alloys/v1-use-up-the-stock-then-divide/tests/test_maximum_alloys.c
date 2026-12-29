#include "maximum_alloys.h"
#include "test.h"

TEST(examples) {
    int one[][3] = {{1, 1, 1}, {1, 1, 10}}, two[][2] = {{2, 1}, {1, 2}, {1, 1}}, three[][1] = {{1}};
    CHECK_INT(2, max_number_of_alloys(3, 2, 15, one, (int[]){0, 0, 0}, (int[]){1, 2, 3}));
    CHECK_INT(5, max_number_of_alloys(3, 2, 15, one, (int[]){0, 0, 100}, (int[]){1, 2, 3}));
    CHECK_INT(2, max_number_of_alloys(2, 3, 10, two, (int[]){1, 1}, (int[]){5, 5}));
    CHECK_INT(0, max_number_of_alloys(1, 1, 0, three, (int[]){0}, (int[]){1}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
