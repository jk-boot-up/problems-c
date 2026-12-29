#include "words_from_characters.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int count_characters(char *const *words, int n, const char *chars) {
    char *left = copy_str(chars);
    int total = 0;
    for (int i = 0; i < n; i++) {
        const char *letter = words[i];
        strcpy(left, chars);
        for (char *at; *letter && (at = strchr(left, *letter)); letter++) memmove(at, at + 1, strlen(at));
        if (!*letter) total += (int)strlen(words[i]);
    }
    free(left);
    return total;
}
