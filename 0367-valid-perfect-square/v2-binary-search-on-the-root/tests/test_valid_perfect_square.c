#include "valid_perfect_square.h"
#include "test.h"

TEST(check) {
    int squares[] = {1, 4, 16, 2147395600, 808201}, others[] = {2, 14, INT_MAX};
    for (int i = 0; i < 5; i++) CHECK(is_perfect_square(squares[i]));
    for (int i = 0; i < 3; i++) CHECK(!is_perfect_square(others[i]));
}

int main(void) {
    RUN(check);
    return test_failures != 0;
}
