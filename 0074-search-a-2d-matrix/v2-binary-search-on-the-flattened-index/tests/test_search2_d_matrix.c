#include "search2_d_matrix.h"
#include "test.h"

TEST(searches) {
    int matrix[][4] = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
    CHECK(search_matrix(3, 4, matrix, 3));
    CHECK(!search_matrix(3, 4, matrix, 13));
    CHECK(search_matrix(3, 4, matrix, 1));
    CHECK(search_matrix(3, 4, matrix, 60));
    CHECK(!search_matrix(3, 4, matrix, 0));
    CHECK(!search_matrix(3, 4, matrix, 61));
}

int main(void) {
    RUN(searches);
    return test_failures != 0;
}
