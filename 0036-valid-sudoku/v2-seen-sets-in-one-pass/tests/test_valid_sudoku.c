#include "valid_sudoku.h"
#include "test.h"

#define VALID_REST ".98....6.", "8...6...3", "4..8.3..1", "7...2...6", ".6....28.", "...419..5", "....8..79"

TEST(valid_board) {
    CHECK(is_valid_sudoku((char *[]){"53..7....", "6..195...", VALID_REST}));
}

TEST(duplicate_in_column) {
    CHECK(!is_valid_sudoku((char *[]){"83..7....", "6..195...", VALID_REST}));
}

TEST(duplicate_in_box) {
    CHECK(!is_valid_sudoku((char *[]){"53..7....", "6.5195...", VALID_REST}));
}

int main(void) {
    RUN(valid_board);
    RUN(duplicate_in_column);
    RUN(duplicate_in_box);
    return test_failures != 0;
}
