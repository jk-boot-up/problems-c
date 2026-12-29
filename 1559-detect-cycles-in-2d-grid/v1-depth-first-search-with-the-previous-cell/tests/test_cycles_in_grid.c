#include "cycles_in_grid.h"
#include "test.h"

TEST(examples) {
    CHECK(contains_cycle(CGRID(4, "aaaa", "abba", "abba", "aaaa")));
    CHECK(contains_cycle(CGRID(4, "ccca", "cdcc", "ccec", "fccc")));
    CHECK(!contains_cycle(CGRID(3, "abb", "bzb", "bba")));
    CHECK(!contains_cycle(CGRID(3, "aaa")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
