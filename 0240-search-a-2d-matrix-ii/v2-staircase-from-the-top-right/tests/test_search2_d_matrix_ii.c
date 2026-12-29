#include "search2_d_matrix_ii.h"
#include "test.h"

TEST(searches) {
    int m[][5] = {{1, 4, 7, 11, 15}, {2, 5, 8, 12, 19}, {3, 6, 9, 16, 22}, {10, 13, 14, 17, 24}, {18, 21, 23, 26, 30}};
    CHECK(search_matrix(5, 5, m, 5));
    CHECK(!search_matrix(5, 5, m, 20));
    CHECK(search_matrix(5, 5, m, 30));
    CHECK(search_matrix(5, 5, m, 1));
    CHECK(!search_matrix(5, 5, m, 0));
}

int main(void) {
    RUN(searches);
    return test_failures != 0;
}
