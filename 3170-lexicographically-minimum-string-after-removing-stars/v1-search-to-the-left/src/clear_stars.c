#include "clear_stars.h"

#include "util.h"

char *clear_stars(const char *s) {
    char *text = copy_str(s);
    int size = 0;
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') continue;
        int best = -1;
        for (int j = i - 1; j >= 0; j--) {
            if (text[j] != '*' && (best < 0 || text[j] < text[best])) best = j;
        }
        text[best] = '*';
    }
    for (int i = 0; text[i]; i++) {
        if (text[i] != '*') text[size++] = text[i];
    }
    text[size] = '\0';
    return text;
}
