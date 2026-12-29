#include "cyclic_shifts.h"
#include "test.h"

TEST(examples) {
    int a[][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, b[][4] = {{1, 2, 1, 2}, {5, 5, 5, 5}, {6, 3, 6, 3}};
    int c[][2] = {{2, 2}, {2, 2}}, d[][3] = {{1, 2, 3}};
    CHECK(!are_similar(3, 3, a, 4));
    CHECK(are_similar(3, 4, b, 2));
    CHECK(are_similar(2, 2, c, 3));
    CHECK(are_similar(1, 3, d, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
