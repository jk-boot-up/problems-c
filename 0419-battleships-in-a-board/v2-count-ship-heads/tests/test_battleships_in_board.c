#include "battleships_in_board.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_battleships(CGRID(4, "X..X", "...X", "...X")));
    CHECK_INT(0, count_battleships(CGRID(1, ".")));
    CHECK_INT(3, count_battleships(CGRID(4, "XX.X", "...X", "X...")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
