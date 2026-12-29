#include "words_from_characters.h"

#include <stdbool.h>
#include <string.h>

int count_characters(char *const *words, int n, const char *chars) {
    int supply[26] = {0}, total = 0;
    for (; *chars; chars++) supply[*chars - 'a']++;
    for (int i = 0; i < n; i++) {
        int used[26] = {0};
        bool good = true;
        for (const char *c = words[i]; *c; c++) good &= ++used[*c - 'a'] <= supply[*c - 'a'];
        if (good) total += (int)strlen(words[i]);
    }
    return total;
}
