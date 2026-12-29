#include "valid_word.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define VOWELS "aeiouAEIOU"
#define CONSONANTS "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ"

bool is_valid(const char *word) {
    size_t n = strlen(word);
    return n >= 3 && strspn(word, "0123456789" VOWELS CONSONANTS) == n && strpbrk(word, VOWELS) && strpbrk(word, CONSONANTS);
}
