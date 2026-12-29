#include "snakes_and_ladders.h"
#include "test.h"

TEST(example) {
    int board[][6] = {
        {-1, -1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1, -1},
        {-1, 35, -1, -1, 13, -1}, {-1, -1, -1, -1, -1, -1}, {-1, 15, -1, -1, -1, -1}};
    CHECK_INT(4, snakes_and_ladders(6, board));
}

TEST(small) {
    int board[][2] = {{-1, -1}, {-1, 3}};
    CHECK_INT(1, snakes_and_ladders(2, board));
}

TEST(plain_board) {
    int board[][3] = {{-1, -1, -1}, {-1, -1, -1}, {-1, -1, -1}};
    CHECK_INT(2, snakes_and_ladders(3, board));
}

int main(void) {
    RUN(example);
    RUN(small);
    RUN(plain_board);
    return test_failures != 0;
}
