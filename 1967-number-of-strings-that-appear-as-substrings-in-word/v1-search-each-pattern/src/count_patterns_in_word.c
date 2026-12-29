#include "count_patterns_in_word.h"

#include <stdlib.h>
#include <string.h>

int num_of_strings(char *const *patterns, int n, const char *word) {
    int count = 0;
    for (int i = 0; i < n; i++) count += strstr(word, patterns[i]) != NULL;
    return count;
}
