#include "sort_vowels.h"

#include <string.h>

#include "util.h"

char *sort_vowels(const char *s) {
    static const char vowels[] = "AEIOUaeiou";
    int count[10] = {0}, next = 0;
    for (int i = 0; s[i]; i++) {
        const char *vowel = strchr(vowels, s[i]);
        if (vowel) count[vowel - vowels]++;
    }
    char *out = copy_str(s);
    for (int i = 0; out[i]; i++) {
        if (!strchr(vowels, out[i])) continue;
        while (count[next] == 0) next++;
        out[i] = vowels[next];
        count[next]--;
    }
    return out;
}
