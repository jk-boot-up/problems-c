#include "kth_symbol_in_grammar.h"
#include "test.h"

TEST(symbol) {
    CHECK_INT(0, kth_grammar(1, 1));
    CHECK_INT(0, kth_grammar(2, 1));
    CHECK_INT(1, kth_grammar(2, 2));
    CHECK_INT(1, kth_grammar(3, 3));
    CHECK_INT(0, kth_grammar(3, 4));
    CHECK_INT(1, kth_grammar(4, 5));
    CHECK_INT(0, kth_grammar(30, 434991989));
}

TEST(matches_built_rows) {
    int row[512] = {0};
    for (int n = 1, length = 1; n <= 10; n++, length *= 2) {
        for (int k = 1; k <= length; k++) CHECK_INT(row[k - 1], kth_grammar(n, k));
        for (int i = length - 1; i >= 0 && length < 512; i--) {
            row[2 * i + 1] = 1 - row[i];
            row[2 * i] = row[i];
        }
    }
}

int main(void) {
    RUN(symbol);
    RUN(matches_built_rows);
    return test_failures != 0;
}
