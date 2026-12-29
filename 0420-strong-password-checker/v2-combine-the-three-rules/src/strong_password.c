#include "strong_password.h"

#include <ctype.h>
#include <string.h>

#include "util.h"

int strong_password_checker(const char *password) {
    int n = (int)strlen(password), lower = 1, upper = 1, digit = 1, replacements = 0;
    int runs[3] = {0}; /* runs of 3 and more, by length % 3 */
    for (int i = 0, j; i < n; i = j) {
        unsigned char c = (unsigned char)password[i];
        if (islower(c)) lower = 0;
        else if (isupper(c)) upper = 0;
        else if (isdigit(c)) digit = 0;
        for (j = i; password[j] == password[i];) j++;
        if (j - i < 3) continue;
        replacements += (j - i) / 3;
        runs[(j - i) % 3]++;
    }
    int missing = lower + upper + digit;
    if (n < 6) return imax(6 - n, missing);
    if (n <= 20) return imax(replacements, missing);
    int deletions = n - 20, left = deletions;
    for (int cost = 1; cost <= 2; cost++) { /* so many deletions save one replacement */
        int saved = imin(runs[cost - 1], left / cost);
        replacements -= saved;
        left -= saved * cost;
    }
    replacements = imax(0, replacements - left / 3);
    return deletions + imax(replacements, missing);
}
