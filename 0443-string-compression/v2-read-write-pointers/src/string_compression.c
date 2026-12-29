#include "string_compression.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compress(char *chars, int n) {
    int write = 0;
    for (int read = 0; read < n;) {
        char c = chars[read];
        int start = read;
        while (read < n && chars[read] == c) read++;
        chars[write++] = c;
        if (read - start > 1) {
            char count[12];
            int digits = snprintf(count, sizeof count, "%d", read - start);
            memcpy(chars + write, count, (size_t)digits);
            write += digits;
        }
    }
    return write;
}
