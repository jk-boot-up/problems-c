#include "remove_duplicate_letters.h"

#include <stdbool.h>

#include "util.h"

char *remove_duplicate_letters(const char *s) {
    int last[26] = {0}, size = 0;
    bool used[26] = {false};
    char out[27];
    for (int i = 0; s[i]; i++) last[s[i] - 'a'] = i;
    for (int i = 0; s[i]; i++) {
        if (used[s[i] - 'a']) continue;
        while (size > 0 && out[size - 1] > s[i] && last[out[size - 1] - 'a'] > i) used[out[--size] - 'a'] = false;
        out[size++] = s[i];
        used[s[i] - 'a'] = true;
    }
    return copy_mem(out, size);
}
