#include "russian_doll_envelopes.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_envelopes(ROWS(2, {5, 4}, {6, 4}, {6, 7}, {2, 3})));
    CHECK_INT(1, max_envelopes(ROWS(2, {1, 1}, {1, 1}, {1, 1})));
    CHECK_INT(5, max_envelopes(ROWS(2, {2, 100}, {3, 200}, {4, 300}, {5, 500}, {5, 400}, {5, 250}, {6, 370}, {6, 360}, {7, 380})));
    CHECK_INT(1, max_envelopes(ROWS(2, {4, 5}, {4, 6}, {4, 7})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
