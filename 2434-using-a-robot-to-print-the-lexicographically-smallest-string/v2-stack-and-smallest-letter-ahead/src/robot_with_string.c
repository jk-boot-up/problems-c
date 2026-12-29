#include "robot_with_string.h"

#include <stdlib.h>

#include "vec.h"

char *robot_with_string(const char *s) {
    int left[27] = {0}, min = 0;
    left[26] = 1; /* stops the search for min at the end */
    for (const char *c = s; *c; c++) left[*c - 'a']++;
    StrBuf stack = {0}, paper = {0};
    for (; *s; s++) {
        sb_char(&stack, *s);
        left[*s - 'a']--;
        while (left[min] == 0) min++;
        while (stack.len > 0 && stack.data[stack.len - 1] - 'a' <= min) sb_char(&paper, stack.data[--stack.len]);
    }
    free(stack.data);
    return sb_take(&paper);
}
