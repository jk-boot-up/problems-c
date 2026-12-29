#include "vowel_spellchecker.h"
#include "test.h"

TEST(examples) {
    const char *expected[] = {"kite", "KiTe", "KiTe", "Hare", "hare", "", "", "KiTe", "", "KiTe"}, *out[10];
    spellchecker(STRS("KiTe", "kite", "hare", "Hare"),
                 STRS("kite", "Kite", "KiTe", "Hare", "HARE", "Hear", "hear", "keti", "keet", "keto"), out);
    for (int i = 0; i < 10; i++) CHECK_STR(expected[i], out[i]);
    spellchecker(STRS("yellow"), STRS("YellOw"), out);
    CHECK_STR("yellow", out[0]);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
