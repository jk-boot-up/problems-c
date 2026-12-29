#include "find_the_difference.h"

char find_the_difference(const char *s, const char *t) {
    int count[26] = {0};
    for (; *t; t++) count[*t - 'a']++;
    for (; *s; s++) count[*s - 'a']--;
    char c = 'a';
    while (count[c - 'a'] == 0) c++;
    return c;
}
