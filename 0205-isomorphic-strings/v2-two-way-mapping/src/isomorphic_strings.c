#include "isomorphic_strings.h"

#include <stdbool.h>

bool is_isomorphic(const char *s, const char *t) {
    unsigned char s_to_t[256] = {0}, t_to_s[256] = {0};
    for (; *s; s++, t++) {
        unsigned char a = (unsigned char)*s, b = (unsigned char)*t;
        if (s_to_t[a] == 0 && t_to_s[b] == 0) {
            s_to_t[a] = b;
            t_to_s[b] = a;
        } else if (s_to_t[a] != b || t_to_s[b] != a) {
            return false;
        }
    }
    return true;
}
