#include "robot_with_string.h"

#include <stdlib.h>

#include "vec.h"

char *robot_with_string(const char *s) {
    StrBuf stack = {0}, paper = {0};
    for (; *s; s++) {
        sb_char(&stack, *s);
        char min = 'z';
        for (const char *rest = s + 1; *rest; rest++) {
            if (*rest < min) min = *rest;
        }
        while (stack.len > 0 && stack.data[stack.len - 1] <= min) sb_char(&paper, stack.data[--stack.len]);
    }
    free(stack.data);
    return sb_take(&paper);
}
