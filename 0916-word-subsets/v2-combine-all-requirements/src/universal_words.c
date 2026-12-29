#include "universal_words.h"

#include <string.h>

#include "util.h"
#include "vec.h"

static void count_letters(const char *word, int count[26]) {
    memset(count, 0, 26 * sizeof *count);
    for (; *word; word++) count[*word - 'a']++;
}

StrVec word_subsets(char *const *words1, int m, char *const *words2, int n) {
    int needed[26] = {0}, count[26];
    for (int j = 0; j < n; j++) {
        count_letters(words2[j], count);
        for (int c = 0; c < 26; c++) needed[c] = imax(needed[c], count[c]);
    }
    StrVec out = {0};
    for (int i = 0; i < m; i++) {
        count_letters(words1[i], count);
        int c = 0;
        while (c < 26 && count[c] >= needed[c]) c++;
        if (c == 26) strvec_push(&out, copy_str(words1[i]));
    }
    return out;
}
