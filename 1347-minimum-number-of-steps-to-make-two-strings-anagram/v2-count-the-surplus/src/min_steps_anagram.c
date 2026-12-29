#include "min_steps_anagram.h"

#include "util.h"

int min_steps(const char *s, const char *t) {
    int diff[26] = {0}, steps = 0;
    for (; *s; s++, t++) {
        diff[*s - 'a']++;
        diff[*t - 'a']--;
    }
    for (int i = 0; i < 26; i++) steps += imax(0, diff[i]);
    return steps;
}
