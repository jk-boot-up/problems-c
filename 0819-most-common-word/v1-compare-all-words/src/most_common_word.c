#include "most_common_word.h"

#include <ctype.h>
#include <stdbool.h>
#include <string.h>

#include "util.h"
#include "vec.h"

static bool is_banned(const char *word, char *const *banned, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(word, banned[i]) == 0) return true;
    }
    return false;
}

char *most_common_word(const char *paragraph, char *const *banned, int count) {
    StrVec words = {0};
    for (const char *at = paragraph; *at;) {
        int length = 0;
        while (isalpha((unsigned char)at[length])) length++;
        if (length == 0) {
            at++;
            continue;
        }
        char *word = copy_mem(at, length);
        for (char *c = word; *c; c++) *c = (char)tolower((unsigned char)*c);
        strvec_push(&words, word);
        at += length;
    }
    const char *best = "";
    int most = 0;
    for (int i = 0; i < words.len; i++) {
        if (is_banned(words.data[i], banned, count)) continue;
        int equal = 0;
        for (int j = 0; j < words.len; j++) equal += strcmp(words.data[i], words.data[j]) == 0;
        if (equal <= most) continue;
        most = equal;
        best = words.data[i];
    }
    char *result = copy_str(best);
    strvec_free(&words);
    return result;
}
