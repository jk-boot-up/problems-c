#include "integer_to_english.h"

#include "util.h"
#include "vec.h"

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
