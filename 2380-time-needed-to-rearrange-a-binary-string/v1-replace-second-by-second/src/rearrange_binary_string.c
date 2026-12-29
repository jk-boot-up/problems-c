#include "rearrange_binary_string.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int seconds_to_remove_occurrences(const char *s) {
    char *text = copy_str(s);
    int time = 0;
    for (; strstr(text, "01"); time++) {
        for (char *p = text; (p = strstr(p, "01")); p += 2) {
            p[0] = '1';
            p[1] = '0';
        }
    }
    free(text);
    return time;
}
