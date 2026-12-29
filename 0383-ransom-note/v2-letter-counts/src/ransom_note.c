#include "ransom_note.h"

#include <stdbool.h>

bool can_construct(const char *ransom_note, const char *magazine) {
    int count[26] = {0};
    for (; *magazine; magazine++) count[*magazine - 'a']++;
    for (; *ransom_note; ransom_note++) {
        if (--count[*ransom_note - 'a'] < 0) return false;
    }
    return true;
}
