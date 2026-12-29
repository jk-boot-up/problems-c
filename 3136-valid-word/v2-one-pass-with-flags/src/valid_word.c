#include "valid_word.h"

#include <ctype.h>
#include <stdbool.h>
#include <string.h>

bool is_valid(const char *word) {
    if (strlen(word) < 3) return false;
    bool vowel = false, consonant = false;
    for (; *word; word++) {
        if (strchr("aeiouAEIOU", *word)) vowel = true;
        else if (isalpha((unsigned char)*word)) consonant = true;
        else if (!isdigit((unsigned char)*word)) return false;
    }
    return vowel && consonant;
}
