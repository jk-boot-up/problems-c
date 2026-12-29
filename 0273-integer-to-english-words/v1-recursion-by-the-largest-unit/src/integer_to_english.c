#include "integer_to_english.h"

#include "util.h"
#include "vec.h"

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
