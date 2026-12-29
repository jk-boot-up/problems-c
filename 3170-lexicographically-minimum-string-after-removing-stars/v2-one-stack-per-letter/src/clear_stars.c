#include "clear_stars.h"

#include "util.h"
#include "vec.h"

char *clear_stars(const char *s) {
    char *text = copy_str(s);
    Vec places[26] = {{0}}; /* a stack of indices for each letter */
    int size = 0;
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') {
            vec_push(&places[text[i] - 'a'], i);
            continue;
        }
        int smallest = 0;
        while (places[smallest].len == 0) smallest++;
        text[vec_pop(&places[smallest])] = '*';
    }
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') text[size++] = text[i];
    }
    text[size] = '\0';
    for (int i = 0; i < 26; i++) vec_free(&places[i]);
    return text;
}
