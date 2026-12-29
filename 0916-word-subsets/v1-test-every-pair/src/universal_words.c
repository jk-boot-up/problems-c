#include "universal_words.h"

#include <stdbool.h>
#include <string.h>

#include "util.h"
#include "vec.h"

StrVec word_subsets(char *const *words1, int m, char *const *words2, int n) {
    StrVec out = {0};
    for (int i = 0; i < m; i++) {
        int count[26] = {0};
        for (const char *c = words1[i]; *c; c++) count[*c - 'a']++;
        bool universal = true;
        for (int j = 0; j < n && universal; j++) {
            int left[26];
            memcpy(left, count, sizeof left);
            for (const char *c = words2[j]; *c && universal; c++) universal = --left[*c - 'a'] >= 0;
        }
        if (universal) strvec_push(&out, copy_str(words1[i]));
    }
    return out;
}
