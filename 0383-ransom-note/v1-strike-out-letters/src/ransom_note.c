#include "ransom_note.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

bool can_construct(const char *ransom_note, const char *magazine) {
    char *letters = copy_str(magazine);
    bool enough = true;
    for (const char *c = ransom_note; *c && enough; c++) {
        char *at = strchr(letters, *c);
        enough = at != NULL;
        if (at) memmove(at, at + 1, strlen(at)); /* also moves the final '\0' */
    }
    free(letters);
    return enough;
}
