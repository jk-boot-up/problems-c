#include "rotating_the_box.h"
#include "test.h"

static void check(const char *expected, int m, int n, char box[m][n + 1]) {
    char out[n][m + 1], text[64] = "";
    rotate_the_box(m, n, box, out);
    for (int i = 0; i < n; i++) {
        if (i > 0) strcat(text, "/");
        strcat(text, out[i]);
    }
    CHECK_STR(expected, text);
}

TEST(examples) {
    check("./#/#", CGRID(3, "#.#"));
    check("#./##/**/..", CGRID(4, "#.*.", "##*."));
    check(".##/.##/##*/#*./#.*/#..", CGRID(6, "##*.*.", "###*..", "###.#."));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
