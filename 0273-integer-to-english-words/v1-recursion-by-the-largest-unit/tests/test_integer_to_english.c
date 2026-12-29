#include "integer_to_english.h"
#include "test.h"

TEST(words) {
    CHECK_STR_FREE("Zero", number_to_words(0));
    CHECK_STR_FREE("Five", number_to_words(5));
    CHECK_STR_FREE("Thirteen", number_to_words(13));
    CHECK_STR_FREE("Twenty", number_to_words(20));
    CHECK_STR_FREE("One Hundred", number_to_words(100));
    CHECK_STR_FREE("One Hundred Twenty Three", number_to_words(123));
    CHECK_STR_FREE("Twelve Thousand Three Hundred Forty Five", number_to_words(12345));
    CHECK_STR_FREE("One Million Two Hundred Thirty Four Thousand Five Hundred Sixty Seven", number_to_words(1234567));
    CHECK_STR_FREE("One Million", number_to_words(1000000));
    CHECK_STR_FREE("One Million Ten", number_to_words(1000010));
    CHECK_STR_FREE("Two Billion One Hundred Forty Seven Million Four Hundred Eighty Three Thousand Six Hundred Forty Seven",
                   number_to_words(INT_MAX));
}

int main(void) {
    RUN(words);
    return test_failures != 0;
}
