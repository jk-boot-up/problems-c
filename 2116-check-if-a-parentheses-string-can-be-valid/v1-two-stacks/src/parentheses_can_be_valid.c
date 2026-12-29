#include "parentheses_can_be_valid.h"

#include <stdbool.h>
#include <string.h>

#include "vec.h"

bool can_be_valid(const char *s, const char *locked) {
    Vec open = {0}, loose = {0}; /* indices of the locked opening and of the changeable parentheses */
    bool valid = strlen(s) % 2 == 0;
    for (int i = 0; s[i] && valid; i++) {
        if (locked[i] == '0') vec_push(&loose, i);
        else if (s[i] == '(') vec_push(&open, i);
        else if (open.len > 0) vec_pop(&open);
        else if (loose.len > 0) vec_pop(&loose);
        else valid = false;
    }
    while (open.len > 0 && loose.len > 0 && vec_top(&open) < vec_top(&loose)) {
        vec_pop(&open);
        vec_pop(&loose);
    }
    valid = valid && open.len == 0;
    vec_free(&open);
    vec_free(&loose);
    return valid;
}
