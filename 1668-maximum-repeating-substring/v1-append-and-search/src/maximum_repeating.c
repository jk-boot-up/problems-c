#include "maximum_repeating.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

int max_repeating(const char *sequence, const char *word) {
    int k = 0;
    StrBuf pattern = {0};
    sb_str(&pattern, word);
    for (; strstr(sequence, pattern.data); k++) sb_str(&pattern, word);
    free(pattern.data);
    return k;
}
