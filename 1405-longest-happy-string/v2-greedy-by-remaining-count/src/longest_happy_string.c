#include "longest_happy_string.h"

#include <stdbool.h>

#include "vec.h"

char *longest_diverse_string(int a, int b, int c) {
    int left[] = {a, b, c};
    StrBuf out = {0};
    while (true) {
        int best = -1; /* the letter with the most copies left that is allowed here */
        for (int i = 0; i < 3; i++) {
            int n = out.len;
            bool blocked = n >= 2 && out.data[n - 1] == 'a' + i && out.data[n - 2] == 'a' + i;
            if (left[i] > 0 && !blocked && (best < 0 || left[i] > left[best])) best = i;
        }
        if (best < 0) return sb_take(&out);
        sb_char(&out, (char)('a' + best));
        left[best]--;
    }
}
