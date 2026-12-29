#include "hamster_food_buckets.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "vec.h"

int minimum_buckets(const char *hamsters) {
    StrBuf bordered = {0}; /* a border is like a hamster */
    sb_char(&bordered, 'H');
    sb_str(&bordered, hamsters);
    sb_char(&bordered, 'H');
    char *text = sb_take(&bordered);
    bool possible = strstr(text, "HHH") == NULL;
    free(text);
    if (!possible) return -1;
    int buckets = 0;
    for (const char *c = hamsters; *c; c++) {
        if (*c != 'H') continue;
        buckets++;
        if (strncmp(c, "H.H", 3) == 0) c += 2; /* one bucket for two */
    }
    return buckets;
}
