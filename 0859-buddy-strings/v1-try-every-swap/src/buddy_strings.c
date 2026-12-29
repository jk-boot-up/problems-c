#include "buddy_strings.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

static void swap(char *a, char *b) {
    char old = *a;
    *a = *b;
    *b = old;
}

bool buddy_strings(const char *s, const char *goal) {
    char *text = copy_str(s);
    bool found = false;
    for (int i = 0; text[i] && !found; i++) {
        for (int j = i + 1; text[j] && !found; j++) {
            swap(&text[i], &text[j]);
            found = strcmp(text, goal) == 0;
            swap(&text[i], &text[j]);
        }
    }
    free(text);
    return found;
}
