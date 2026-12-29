#include "break_palindrome.h"

#include <string.h>

#include "util.h"

char *break_palindrome(const char *palindrome) {
    int n = (int)strlen(palindrome), i = 0;
    if (n == 1) return copy_str("");
    char *text = copy_str(palindrome);
    while (i < n / 2 && text[i] == 'a') i++;
    if (i < n / 2) text[i] = 'a';
    else text[n - 1] = 'b'; /* only a's, except perhaps in the middle */
    return text;
}
