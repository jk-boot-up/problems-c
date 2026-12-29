#include "longest_substring_k_repeating.h"

#include "util.h"

int longest_substring(const char *s, int k) {
    int best = 0;
    for (int target = 1; target <= 26; target++) { /* number of different letters in the window */
        int count[26] = {0}, distinct = 0, enough = 0;
        for (int lo = 0, hi = 0; s[hi]; hi++) {
            int c = s[hi] - 'a';
            if (count[c]++ == 0) distinct++;
            if (count[c] == k) enough++;
            while (distinct > target) {
                int d = s[lo++] - 'a';
                if (count[d]-- == k) enough--;
                if (count[d] == 0) distinct--;
            }
            if (distinct == target && enough == target) best = imax(best, hi - lo + 1);
        }
    }
    return best;
}
