#include "maximum_balloons.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

int max_number_of_balloons(const char *text) {
    char *letters = copy_str(text);
    int used = 0;
    while (true) {
        char *found = strchr(letters, "balloon"[used % 7]);
        if (!found) break;
        memmove(found, found + 1, strlen(found)); /* with the '\0' at the end */
        used++;
    }
    free(letters);
    return used / 7;
}
