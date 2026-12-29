#include "strong_password.h"

#include <ctype.h>
#include <string.h>

#include "heap.h"
#include "util.h"

int strong_password_checker(const char *password) {
    int n = (int)strlen(password), kinds = 0, replacements = 0;
    Heap runs = {0}; /* lengths of 3 and more; those with the smallest remainder modulo 3 on top */
    for (int i = 0, j; i < n; i = j) {
        unsigned char c = (unsigned char)password[i];
        kinds |= islower(c) ? 1 : isupper(c) ? 2 : isdigit(c) ? 4 : 0;
        for (j = i; password[j] == password[i];) j++;
        if (j - i >= 3) heap_push(&runs, (j - i) % 3, j - i, 0);
    }
    int missing = 3 - __builtin_popcount((unsigned)kinds), deletions = imax(0, n - 20);
    for (int k = 0; k < deletions && runs.len > 0; k++) {
        long long length = heap_pop(&runs).key2 - 1;
        if (length >= 3) heap_push(&runs, length % 3, length, 0);
    }
    while (runs.len > 0) replacements += (int)heap_pop(&runs).key2 / 3;
    heap_free(&runs);
    return n < 6 ? imax(6 - n, missing) : deletions + imax(replacements, missing);
}
