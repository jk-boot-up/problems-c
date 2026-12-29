#include "word_search.h"
#include "test.h"

#define BOARD CGRID(4, "ABCE", "SFCS", "ADEE")

TEST(searches) {
    CHECK(exist(BOARD, "ABCCED"));
    CHECK(exist(BOARD, "SEE"));
    CHECK(!exist(BOARD, "ABCB"));
    CHECK(exist(BOARD, "ASADFBCCEESE"));
}

int main(void) {
    RUN(searches);
    return test_failures != 0;
}
