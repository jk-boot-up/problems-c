#include "shopping_offers.h"
#include "test.h"

TEST(examples) {
    int a[][3] = {{3, 0, 5}, {1, 2, 10}}, b[][4] = {{1, 1, 0, 4}, {2, 2, 1, 9}}, c[][2] = {{2, 9}};
    CHECK_INT(14, shopping_offers((int[]){2, 5}, 2, 2, a, (int[]){3, 2}));
    CHECK_INT(11, shopping_offers((int[]){2, 3, 4}, 3, 2, b, (int[]){1, 2, 1}));
    CHECK_INT(6, shopping_offers((int[]){3}, 1, 1, c, (int[]){2}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
