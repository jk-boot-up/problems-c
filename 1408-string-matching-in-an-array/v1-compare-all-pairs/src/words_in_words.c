#include "words_in_words.h"

#include <string.h>

#include "util.h"
#include "vec.h"

StrVec string_matching(char *const *words, int n) {
    StrVec out = {0};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j || !strstr(words[j], words[i])) continue;
            strvec_push(&out, copy_str(words[i]));
            break;
        }
    }
    return out;
}
