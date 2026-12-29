#include "balanced_split.h"

int balanced_string_split(const char *s) {
    int balance = 0, parts = 0;
    for (; *s; s++) {
        balance += *s == 'L' ? 1 : -1;
        parts += balance == 0;
    }
    return parts;
}
