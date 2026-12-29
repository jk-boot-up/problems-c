#include "compare_version_numbers.h"

/* Reads the next revision (0 at the end) and moves the text behind it and its point. */
static int next_revision(const char **version) {
    int value = 0;
    const char *s = *version;
    for (; *s && *s != '.'; s++) value = value * 10 + (*s - '0');
    *version = *s ? s + 1 : s;
    return value;
}

int compare_version(const char *version1, const char *version2) {
    while (*version1 || *version2) {
        int a = next_revision(&version1), b = next_revision(&version2);
        if (a != b) return a < b ? -1 : 1;
    }
    return 0;
}
