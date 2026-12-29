#include "number_of_provinces.h"
#include "test.h"

TEST(examples) {
    int one[][3] = {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}, two[][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    CHECK_INT(2, find_circle_num(3, one));
    CHECK_INT(3, find_circle_num(3, two));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
