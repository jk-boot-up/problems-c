#include "palindrome_from_words.h"

int longest_palindrome(char *const *words, int n) {
    int waiting[26][26] = {{0}}, length = 0, twins = 0; /* twins: waiting words with two equal letters */
    for (int i = 0; i < n; i++) {
        int a = words[i][0] - 'a', b = words[i][1] - 'a';
        if (waiting[b][a] > 0) {
            waiting[b][a]--;
            length += 4;
            twins -= a == b;
        } else {
            waiting[a][b]++;
            twins += a == b;
        }
    }
    return length + (twins > 0 ? 2 : 0);
}
