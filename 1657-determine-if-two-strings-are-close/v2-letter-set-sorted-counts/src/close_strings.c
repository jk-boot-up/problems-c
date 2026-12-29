#include "close_strings.h"

#include <stdbool.h>
#include <string.h>

#include "util.h"

bool close_strings(const char *word1, const char *word2) {
    if (strlen(word1) != strlen(word2)) return false;
    int a[26] = {0}, b[26] = {0};
    for (; *word1; word1++) a[*word1 - 'a']++;
    for (; *word2; word2++) b[*word2 - 'a']++;
    for (int i = 0; i < 26; i++) {
        if ((a[i] == 0) != (b[i] == 0)) return false;
    }
    sort_ints(a, 26);
    sort_ints(b, 26);
    return memcmp(a, b, sizeof a) == 0;
}
