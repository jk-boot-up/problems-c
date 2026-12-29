#include "unique_frequencies.h"

#include "hash_map.h"

int min_deletions(const char *s) {
    int count[26] = {0}, deletions = 0;
    for (; *s; s++) count[*s - 'a']++;
    HashMap used = {0};
    for (int i = 0; i < 26; i++) {
        for (int f = count[i]; f > 0 && !map_add(&used, f); f--) deletions++;
    }
    map_free(&used);
    return deletions;
}
