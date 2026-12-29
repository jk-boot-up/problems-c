#include "possible_originals.h"

int possible_string_count(const char *word) {
    int count = 1;
    for (int i = 1; word[i]; i++) count += word[i] == word[i - 1];
    return count;
}
