#include "close_strings.h"

#include <stdbool.h>

bool close_strings(const char *word1, const char *word2) {
    int a[26] = {0}, b[26] = {0};
    for (; *word1; word1++) a[*word1 - 'a']++;
    for (; *word2; word2++) b[*word2 - 'a']++;
    for (int i = 0; i < 26; i++) {
        if ((a[i] == 0) != (b[i] == 0)) return false;
    }
    for (int i = 0; i < 26; i++) { /* find a partner for each count */
        int j = 0;
        while (j < 26 && b[j] != a[i]) j++;
        if (j == 26) return false;
        b[j] = -1;
    }
    return true;
}
