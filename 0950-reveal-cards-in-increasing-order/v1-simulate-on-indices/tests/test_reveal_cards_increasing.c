#include "reveal_cards_increasing.h"
#include "test.h"

TEST(examples) {
    int out[7];
    deck_revealed_increasing(INTS(17, 13, 11, 2, 3, 5, 7), out);
    CHECK_ARR(out, 7, 2, 13, 3, 11, 5, 17, 7);
    deck_revealed_increasing(INTS(1000, 1), out);
    CHECK_ARR(out, 2, 1, 1000);
    deck_revealed_increasing(INTS(4), out);
    CHECK_ARR(out, 1, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
