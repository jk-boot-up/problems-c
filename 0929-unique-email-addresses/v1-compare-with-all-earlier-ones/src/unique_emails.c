#include "unique_emails.h"

#include <stdbool.h>
#include <string.h>

/* Moves on to the next character in front of the '@' that counts, or to the '@'. */
static const char *skip(const char *s) {
    while (*s == '.') s++;
    return *s == '+' ? strchr(s, '@') : s;
}

static bool same(const char *a, const char *b) {
    while (true) {
        a = skip(a);
        b = skip(b);
        if (*a != *b) return false;
        if (*a == '@') return strcmp(a, b) == 0;
        a++;
        b++;
    }
}

int num_unique_emails(char *const *emails, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < i && !same(emails[i], emails[j])) j++;
        count += j == i;
    }
    return count;
}
