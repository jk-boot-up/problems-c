#include "lexicographical_numbers.h"
#include "test.h"

TEST(examples) {
    int out[13];
    lexical_order(13, out);
    CHECK_ARR(out, 13, 1, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9);
    lexical_order(2, out);
    CHECK_ARR(out, 2, 1, 2);
    lexical_order(1, out);
    CHECK_ARR(out, 1, 1);
}

TEST(sorted_like_texts) {
    int sizes[] = {9, 10, 99, 100, 101, 1234, 50000};
    static int out[50000];
    for (int s = 0; s < 7; s++) {
        char before[12] = "", text[12];
        lexical_order(sizes[s], out);
        for (int i = 0; i < sizes[s]; i++) { /* strictly ascending, so no number occurs twice */
            snprintf(text, sizeof text, "%d", out[i]);
            CHECK(out[i] >= 1 && out[i] <= sizes[s] && strcmp(before, text) < 0);
            strcpy(before, text);
        }
    }
}

int main(void) {
    RUN(examples);
    RUN(sorted_like_texts);
    return test_failures != 0;
}
