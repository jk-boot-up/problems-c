#include "find_peak_element.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_peak_element(INTS(1, 2, 3, 1)));
    int i = find_peak_element(INTS(1, 2, 1, 3, 5, 6, 4));
    CHECK(i == 1 || i == 5);
}

TEST(edges) {
    CHECK_INT(0, find_peak_element(INTS(1)));
    CHECK_INT(0, find_peak_element(INTS(3, 2, 1)));
    CHECK_INT(2, find_peak_element(INTS(1, 2, 3)));
}

int main(void) {
    RUN(examples);
    RUN(edges);
    return test_failures != 0;
}
