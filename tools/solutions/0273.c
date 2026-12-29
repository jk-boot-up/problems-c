//// h
/* Returns num >= 0 in English words, such as "One Hundred Twenty Three"; the caller frees the text. */
char *number_to_words(int num);
//// v1
static const char *const SMALL[] = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten",
    "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
static const char *const TENS[] = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
static const int VALUES[] = {1000000000, 1000000, 1000, 100};
static const char *const UNITS[] = {"Billion", "Million", "Thousand", "Hundred"};

static void add(StrBuf *text, const char *word) {
    if (text->len > 0) sb_char(text, ' ');
    sb_str(text, word);
}

/* Appends the words of a number; writes nothing for 0. */
static void words(int num, StrBuf *text) {
    for (int i = 0; i < 4; i++) {
        if (num < VALUES[i]) continue;
        words(num / VALUES[i], text);
        add(text, UNITS[i]);
        words(num % VALUES[i], text);
        return;
    }
    if (num >= 20) {
        add(text, TENS[num / 10]);
        num %= 10;
    }
    if (num > 0) add(text, SMALL[num]);
}

char *number_to_words(int num) {
    if (num == 0) return copy_str("Zero");
    StrBuf text = {0};
    words(num, &text);
    return sb_take(&text);
}
//// v2
static const char *const BELOW_20[] = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten",
    "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
static const char *const TENS[] = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
static const char *const SCALES[] = {"", "Thousand", "Million", "Billion"};
static const int DIVISORS[] = {1, 1000, 1000000, 1000000000};

static void add(StrBuf *text, const char *word) {
    if (text->len > 0) sb_char(text, ' ');
    sb_str(text, word);
}

/* Appends the words of a number from 1 to 999. */
static void spell(int n, StrBuf *text) {
    if (n >= 100) {
        add(text, BELOW_20[n / 100]);
        add(text, "Hundred");
        n %= 100;
    }
    if (n >= 20) {
        add(text, TENS[n / 10]);
        n %= 10;
    }
    if (n > 0) add(text, BELOW_20[n]);
}

char *number_to_words(int num) {
    if (num == 0) return copy_str("Zero");
    StrBuf text = {0};
    for (int g = 3; g >= 0; g--) {
        int chunk = num / DIVISORS[g] % 1000;
        if (chunk == 0) continue;
        spell(chunk, &text);
        if (g > 0) add(&text, SCALES[g]);
    }
    return sb_take(&text);
}
//// test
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
