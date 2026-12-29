#include "h_index.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(3, h_index(INTS(3, 0, 6, 1, 5)));
}

TEST(example2) {
    CHECK_INT(1, h_index(INTS(1, 3, 1)));
}

TEST(no_citations) {
    CHECK_INT(0, h_index(INTS(0, 0)));
}

TEST(all_highly_cited) {
    CHECK_INT(3, h_index(INTS(100, 100, 100)));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(no_citations);
    RUN(all_highly_cited);
    return test_failures != 0;
}
