#include "smallest_distinct_subsequence.h"

#include <stdbool.h>

#include "util.h"

char *smallest_subsequence(const char *s) {
    int ahead[26] = {0}, size = 0;
    char stack[27];
    bool used[26] = {false};
    for (const char *c = s; *c; c++) ahead[*c - 'a']++;
    for (; *s; s++) {
        ahead[*s - 'a']--;
        if (used[*s - 'a']) continue;
        while (size > 0 && stack[size - 1] > *s && ahead[stack[size - 1] - 'a'] > 0) used[stack[--size] - 'a'] = false;
        stack[size++] = *s;
        used[*s - 'a'] = true;
    }
    return copy_mem(stack, size);
}
