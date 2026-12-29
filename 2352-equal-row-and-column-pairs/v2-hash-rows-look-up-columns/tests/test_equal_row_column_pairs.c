#include "equal_row_column_pairs.h"
#include "test.h"

TEST(examples) {
    int one[][3] = {{3, 2, 1}, {1, 7, 6}, {2, 7, 7}};
    CHECK_INT(1, equal_pairs(3, one));
    int two[][4] = {{3, 1, 2, 2}, {1, 4, 4, 5}, {2, 4, 2, 2}, {2, 4, 2, 2}};
    CHECK_INT(3, equal_pairs(4, two));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
