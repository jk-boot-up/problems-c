#include "changing_keys.h"

int count_key_changes(const char *s) {
    int changes = 0;
    for (int i = 1; s[i]; i++) changes += ((s[i] ^ s[i - 1]) & 31) != 0;
    return changes;
}
