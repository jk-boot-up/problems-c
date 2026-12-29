#include "min_swaps_balanced.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int min_swaps(const char *s) {
    char *text = copy_str(s);
    int n = (int)strlen(s), swaps = 0, balance = 0, right = n - 1;
    for (int i = 0; i < n; i++) {
        balance += text[i] == '[' ? 1 : -1;
        if (balance >= 0) continue;
        while (text[right] != '[') right--;
        text[i] = '[';
        text[right] = ']';
        swaps++;
        balance = 1;
    }
    free(text);
    return swaps;
}
