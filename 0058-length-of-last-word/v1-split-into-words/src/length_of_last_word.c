#include "length_of_last_word.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int length_of_last_word(const char *s) {
    char *copy = copy_str(s); /* strtok writes into the text */
    int length = 0;
    for (const char *word = strtok(copy, " "); word; word = strtok(NULL, " ")) length = (int)strlen(word);
    free(copy);
    return length;
}
