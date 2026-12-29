#include "most_profitable_path.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, most_profitable_path((int[][2]){{0, 1}, {1, 2}, {1, 3}, {3, 4}}, 3, INTS(-2, 4, 2, -4, 6)));
    CHECK_INT(-7280, most_profitable_path((int[][2]){{0, 1}}, 1, INTS(-7280, 2350)));
    CHECK_INT(14, most_profitable_path((int[][2]){{0, 1}, {1, 2}, {0, 3}}, 2, INTS(4, 20, 6, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
