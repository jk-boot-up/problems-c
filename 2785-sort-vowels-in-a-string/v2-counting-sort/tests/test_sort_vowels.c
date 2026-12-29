#include "sort_vowels.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("lEOtcede", sort_vowels("lEetcOde"));
    CHECK_STR_FREE("lYmpH", sort_vowels("lYmpH"));
    CHECK_STR_FREE("Aaeu", sort_vowels("uaeA"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
