#include "largest_odd_number.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *largest_odd_number(const char *num) {
    char *best = copy_str("");
    for (int i = 0; num[i]; i++) {
        if (num[i] == '0') continue;
        for (int j = i; num[j]; j++) {
            if ((num[j] - '0') % 2 == 0) continue;
            char *part = copy_mem(num + i, j + 1 - i);
            size_t length = strlen(part), longest = strlen(best);
            if (length > longest || (length == longest && strcmp(part, best) > 0)) {
                char *old = best;
                best = part;
                part = old;
            }
            free(part);
        }
    }
    return best;
}
