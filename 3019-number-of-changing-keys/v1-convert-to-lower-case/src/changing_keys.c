#include "changing_keys.h"

#include <ctype.h>
#include <stdlib.h>

#include "util.h"

int count_key_changes(const char *s) {
    char *keys = copy_str(s);
    for (char *c = keys; *c; c++) *c = (char)tolower((unsigned char)*c);
    int changes = 0;
    for (int i = 1; keys[i]; i++) changes += keys[i] != keys[i - 1];
    free(keys);
    return changes;
}
