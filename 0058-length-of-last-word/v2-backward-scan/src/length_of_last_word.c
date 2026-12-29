#include "length_of_last_word.h"

#include <string.h>

int length_of_last_word(const char *s) {
    int i = (int)strlen(s) - 1;
    while (i >= 0 && s[i] == ' ') {
        i--;
    }
    int length = 0;
    while (i >= 0 && s[i] != ' ') {
        length++;
        i--;
    }
    return length;
}
