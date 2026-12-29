#include "longest_palindrome.h"

#include "hash_map.h"

int longest_palindrome(const char *s) {
    HashMap open = {0};
    int length = 0;
    for (; *s; s++) {
        if (map_add(&open, *s)) continue;
        map_remove(&open, *s);
        length += 2;
    }
    if (open.size > 0) length++;
    map_free(&open);
    return length;
}
