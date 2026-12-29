#include "diagonal_sort.h"
#include "test.h"

TEST(examples) {
    int a[][4] = {{3, 3, 1, 1}, {2, 2, 1, 2}, {1, 1, 1, 2}}, c[][1] = {{7}};
    int b[][6] = {{11, 25, 66, 1, 69, 7}, {23, 55, 17, 45, 15, 52}, {75, 31, 36, 44, 58, 8},
                  {22, 27, 33, 25, 68, 4}, {84, 28, 14, 11, 5, 50}};
    diagonal_sort(3, 4, a);
    CHECK_GRID(a, 1, 1, 1, 1, 1, 2, 2, 2, 1, 2, 3, 3);
    diagonal_sort(5, 6, b);
    CHECK_GRID(b, 5, 17, 4, 1, 52, 7, 11, 11, 25, 45, 8, 69, 14, 23, 25, 44, 58, 15, 22, 27, 31, 36, 50, 66, 84, 28, 75, 33, 55,
               68);
    diagonal_sort(1, 1, c);
    CHECK_GRID(c, 7);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
