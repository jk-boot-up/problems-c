#include "beautiful_arrangement.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_arrangement(2));
    CHECK_INT(1, count_arrangement(1));
    CHECK_INT(3, count_arrangement(3));
    CHECK_INT(8, count_arrangement(4));
    CHECK_INT(24679, count_arrangement(15));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
